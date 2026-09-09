#include "NetworkReceiver.h"
#include "TargetPacket.h"
#include "CoordinateConverter.h"
#include "ThreadSafeQueue.h"
#include "TrackManager.h"
#include "EventBus.h"
#include "Logger.h"
#include "ConfigManager.h"
#include "LinearExtrapolator.h"
#include <cstdio>
#include <thread>
#include <chrono>
#include <atomic>
#include <csignal>
#include <map>
#include <fstream>

// Bien global cho graceful shutdown - atomic vi doc/ghi tu nhieu thread.
// signal handler CHI duoc phep goi cac ham "async-signal-safe" (khong duoc
// goi printf, khong duoc lock mutex...) - vi vay handler chi lam DUY NHAT
// 1 viec don gian: set co bao nay xuong false.
static std::atomic<bool> g_running(true);

void signalHandler(int signum) {
    (void)signum;
    g_running.store(false);
}

struct TimestampedPacket {
    TargetPacket packet;
    std::chrono::steady_clock::time_point recvTime;
};

static ThreadSafeQueue<TimestampedPacket> g_packetQueue;

void networkReceiverThreadFunc(NetworkReceiver& receiver) {
    while (g_running.load()) {
        TargetPacket packet;
        if (!receiver.receivePacket(packet)) {
            continue;  // timeout binh thuong (200ms, xem NetworkReceiver::init) hoac loi that -
                       // ca 2 truong hop deu quay lai kiem tra g_running, khong bi ket
        }

        TimestampedPacket tp;
        tp.packet = packet;
        tp.recvTime = std::chrono::steady_clock::now();
        g_packetQueue.push(tp);
    }
    Logger::instance().info("Network receiver thread exiting cleanly.");
}

LogLevel stringToLogLevel(const std::string& s) {
    if (s == "DEBUG") return LogLevel::DEBUG;
    if (s == "INFO")  return LogLevel::INFO;
    if (s == "WARN")  return LogLevel::WARN;
    if (s == "ERROR") return LogLevel::ERROR;
    return LogLevel::INFO;
}

// ConsoleEventListener - vi du implement IEventListener don gian, chi in ra
// console. Qt GUI (Ngay 16) se implement 1 listener khac (QtEventListener)
// lam viec tuong tu nhung cap nhat widget thay vi printf - Core Engine
// KHONG can biet/sua doi gi de ho tro listener moi.
class ConsoleEventListener : public IEventListener {
public:
    void onTrackCreated(uint32_t trackId) override {
        printf("[EVENT] Track created: id=%u\n", trackId);
    }
    void onTrackLost(uint32_t trackId) override {
        printf("[EVENT] Track lost: id=%u\n", trackId);
    }
    void onThreatLevelChanged(uint32_t trackId, ThreatLevel newLevel) override {
        printf("[EVENT] Threat level changed: id=%u -> %s\n",
               trackId, ThreatScorer::levelToString(newLevel));
    }
};

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);

    // Dang ky signal handler cho SIGINT (Ctrl+C) va SIGTERM (kill mac dinh) -
    // thay vi de OS giet tien trinh dot ngot, ta tu dieu khien qua trinh thoat.
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    ConfigManager::instance().loadFromFile("config.json");
    Logger::instance().setMinLevel(stringToLogLevel(ConfigManager::instance().getMinLogLevel()));
    if (!ConfigManager::instance().getLogFilePath().empty()) {
        Logger::instance().openLogFile(ConfigManager::instance().getLogFilePath());
    }

    const uint16_t PORT = ConfigManager::instance().getUdpPort();

    NetworkReceiver receiver(PORT);
    if (!receiver.init()) {
        Logger::instance().error("Failed to initialize NetworkReceiver. Exiting.");
        return 1;
    }

    EventBus eventBus;
    ConsoleEventListener consoleListener;
    eventBus.subscribe(&consoleListener);

    TrackManager trackManager(
        eventBus, std::chrono::milliseconds(ConfigManager::instance().getStaleTimeoutMs()));

    // Ghi log CSV de Python analysis script (Ngay 21) doc lai, so sanh Kalman
    // vs Linear Extrapolation baseline. Moi track co 1 LinearExtrapolator
    // rieng (khong lien quan Kalman cua Track, chi de SO SANH).
    //
    // LUU Y VE CACH SO SANH (gioi han da biet, can noi ro neu bi hoi): cot
    // "kalman_*" trong file la trang thai SAU KHI DA FUSION voi measurement
    // hien tai (post-update, ky vong gan raw vi Kalman co chu dich "tin"
    // vao measurement o muc do nhat dinh) - trong khi "linear_pred_*" la DU
    // DOAN THUAN TUY dua tren van toc cu, TRUOC KHI thay measurement moi (so
    // sanh "cong bang" hon vi khong "gian lan" nhin truoc du lieu). So sanh
    // day du hon can lay ca trang thai Kalman TRUOC update (chua lam trong
    // pham vi nay) - nhung van cho thay xu huong Linear "tre" hon nhieu khi
    // muc tieu doi huong (constant_turn) so voi khi bay thang deu.
    std::map<uint32_t, LinearExtrapolator> linearExtrapolators;
    std::map<uint32_t, std::chrono::steady_clock::time_point> lastPacketTime;
    std::ofstream csvFile("tracking_log.csv");
    csvFile << "timestamp_ms,track_id,raw_x,raw_y,raw_z,"
               "kalman_x,kalman_y,kalman_z,linear_pred_x,linear_pred_y,linear_pred_z\n";

    std::thread networkThread(networkReceiverThreadFunc, std::ref(receiver));

    Logger::instance().info("Core Engine started (multithreaded). Waiting for packets... "
                             "(Ctrl+C de dung an toan)");

    long long totalLatencyUs = 0;
    long long packetCount = 0;
    auto lastStaleCheck = std::chrono::steady_clock::now();
    const auto staleCheckInterval =
        std::chrono::milliseconds(ConfigManager::instance().getStaleCheckIntervalMs());

    while (g_running.load()) {
        TimestampedPacket tp;
        bool gotPacket = g_packetQueue.tryPop(tp, std::chrono::milliseconds(200));

        auto now = std::chrono::steady_clock::now();
        if (now - lastStaleCheck > staleCheckInterval) {
            trackManager.checkStaleTracks();
            lastStaleCheck = now;
        }

        if (!gotPacket) {
            continue;
        }

        if (!validatePacket(tp.packet)) {
            Logger::instance().warn("Checksum mismatch for track_id=" +
                                     std::to_string(tp.packet.track_id) + ", dropping packet.");
            continue;
        }

        CartesianPos rawPos = CoordinateConverter::polarToCartesian(
            tp.packet.range_m, tp.packet.azimuth_rad, tp.packet.elevation_rad);

        // Du doan linear TRUOC KHI cap nhat measurement moi vao extrapolator -
        // dam bao day la du doan "cong bang" (khong nhin truoc du lieu).
        uint32_t trackId = tp.packet.track_id;
        CartesianPos linearPred = rawPos;  // gia tri mac dinh cho lan dau tien (chua co lich su)
        float dtForLinear = 0.0f;
        auto itLin = linearExtrapolators.find(trackId);
        if (itLin != linearExtrapolators.end() && lastPacketTime.count(trackId)) {
            dtForLinear = std::chrono::duration<float>(now - lastPacketTime[trackId]).count();
            linearPred = itLin->second.predict(dtForLinear);
        }

        trackManager.updateTrack(trackId, rawPos, tp.packet.rcs_m2);

        // Cap nhat (hoac tao moi) LinearExtrapolator SAU KHI da lay du doan o tren
        if (itLin == linearExtrapolators.end()) {
            linearExtrapolators.emplace(trackId, LinearExtrapolator(rawPos));
        } else {
            itLin->second.update(rawPos, dtForLinear);
        }
        lastPacketTime[trackId] = now;

        auto track = trackManager.getTrack(trackId);
        if (track) {
            CartesianPos filteredPos = track->getFilteredPosition();
            ThreatAssessment threat = track->getThreatAssessment();

            csvFile << std::chrono::duration_cast<std::chrono::milliseconds>(
                            now.time_since_epoch()).count()
                    << "," << trackId << ","
                    << rawPos.x << "," << rawPos.y << "," << rawPos.z << ","
                    << filteredPos.x << "," << filteredPos.y << "," << filteredPos.z << ","
                    << linearPred.x << "," << linearPred.y << "," << linearPred.z << "\n";
            csvFile.flush();  // flush ngay - nho bai hoc Ngay 3 ve buffering

            long long latencyUs = std::chrono::duration_cast<std::chrono::microseconds>(
                now - tp.recvTime).count();
            totalLatencyUs += latencyUs;
            packetCount++;

            printf("[main] id=%u  raw=(%.1f,%.1f,%.1f)  kalman=(%.1f,%.1f,%.1f)  "
                   "threat=%s  dist=%.0fm  active=%zu  avg_lat=%lldus\n",
                   trackId, rawPos.x, rawPos.y, rawPos.z,
                   filteredPos.x, filteredPos.y, filteredPos.z,
                   ThreatScorer::levelToString(threat.level), threat.distanceToOrigin_m,
                   trackManager.getActiveTrackCount(),
                   packetCount > 0 ? totalLatencyUs / packetCount : 0);
        }
    }

    Logger::instance().info("Shutdown signal received. Waiting for network thread to exit...");
    networkThread.join();  // gio se THUC SU chay toi day, khong con bi treo vo han
    Logger::instance().info("Core Engine shut down cleanly.");

    return 0;
}
