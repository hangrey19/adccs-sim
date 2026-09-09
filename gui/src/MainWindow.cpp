#include "MainWindow.h"
#include "CoordinateConverter.h"
#include "ConfigManager.h"
#include "Logger.h"
#include "ThreadSafeQueue.h"
#include "TargetPacket.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QHeaderView>
#include <QCloseEvent>
#include <QDateTime>
#include <chrono>

namespace {

struct TimestampedPacket {
    TargetPacket packet;
    std::chrono::steady_clock::time_point recvTime;
};

// Hang doi rieng cho GUI app - tach biet voi hang doi cua adccs_core (console
// app). 2 executable khac nhau, khong chia se state.
ThreadSafeQueue<TimestampedPacket> g_guiPacketQueue;

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      receiver_(ConfigManager::instance().getUdpPort()),
      trackManager_(eventBus_, std::chrono::milliseconds(ConfigManager::instance().getStaleTimeoutMs())),
      running_(false) {
    setWindowTitle("ADCCS-Sim - Command Console");
    resize(1000, 700);

    ppiWidget_ = new PpiWidget(this);
    tableModel_ = new TrackTableModel(this);
    tableView_ = new QTableView(this);
    tableView_->setModel(tableModel_);
    tableView_->horizontalHeader()->setStretchLastSection(true);
    tableView_->setSelectionBehavior(QAbstractItemView::SelectRows);

    alertLog_ = new QListWidget(this);
    alertLog_->setMaximumHeight(150);

    QWidget* central = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(central);
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(ppiWidget_, 2);

    auto* rightLayout = new QVBoxLayout();
    rightLayout->addWidget(new QLabel("Track List"));
    rightLayout->addWidget(tableView_);
    topLayout->addLayout(rightLayout, 1);

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(new QLabel("Alert Log"));
    mainLayout->addWidget(alertLog_);

    setCentralWidget(central);

    // Ket noi signal (phat tu QtEventListener, co the tu thread xu ly Core
    // Engine) toi slot chay tren GUI thread. AutoConnection (mac dinh) tu
    // phat hien khac thread va tu dong xu ly nhu QueuedConnection.
    connect(&qtListener_, &QtEventListener::trackCreated, this, &MainWindow::onTrackCreatedUi);
    connect(&qtListener_, &QtEventListener::trackLost, this, &MainWindow::onTrackLostUi);
    connect(&qtListener_, &QtEventListener::threatLevelChanged,
            this, &MainWindow::onThreatLevelChangedUi);

    eventBus_.subscribe(&qtListener_);

    // QTimer polling ~30 FPS de cap nhat PPI Display + Table - DOC du lieu tu
    // TrackManager (co mutex noi bo bao ve), khong can them dong bo hoa rieng
    // o day. Tach biet han vi tri hien thi (polling dinh ky) khoi su kien roi
    // rac (Observer/EventBus) - 2 co che bo sung cho nhau, khong trung lap.
    refreshTimer_ = new QTimer(this);
    connect(refreshTimer_, &QTimer::timeout, this, &MainWindow::onRefreshTimer);
    refreshTimer_->start(33);  // ~30 FPS

    startEngine();
}

MainWindow::~MainWindow() {
    stopEngine();
}

void MainWindow::startEngine() {
    if (!receiver_.init()) {
        Logger::instance().error("MainWindow: failed to init NetworkReceiver");
        return;
    }
    running_.store(true);

    networkThread_ = std::thread([this]() {
        while (running_.load()) {
            TargetPacket packet;
            if (!receiver_.receivePacket(packet)) {
                continue;  // timeout binh thuong (200ms) - quay lai kiem tra running_
            }
            TimestampedPacket tp;
            tp.packet = packet;
            tp.recvTime = std::chrono::steady_clock::now();
            g_guiPacketQueue.push(tp);
        }
    });

    processingThread_ = std::thread([this]() {
        auto lastStaleCheck = std::chrono::steady_clock::now();
        auto staleInterval =
            std::chrono::milliseconds(ConfigManager::instance().getStaleCheckIntervalMs());

        while (running_.load()) {
            TimestampedPacket tp;
            bool got = g_guiPacketQueue.tryPop(tp, std::chrono::milliseconds(200));

            auto now = std::chrono::steady_clock::now();
            if (now - lastStaleCheck > staleInterval) {
                trackManager_.checkStaleTracks();
                lastStaleCheck = now;
            }
            if (!got) continue;
            if (!validatePacket(tp.packet)) continue;

            CartesianPos pos = CoordinateConverter::polarToCartesian(
                tp.packet.range_m, tp.packet.azimuth_rad, tp.packet.elevation_rad);
            trackManager_.updateTrack(tp.packet.track_id, pos, tp.packet.rcs_m2);
        }
    });
}

void MainWindow::stopEngine() {
    running_.store(false);
    if (networkThread_.joinable()) networkThread_.join();
    if (processingThread_.joinable()) processingThread_.join();
}

void MainWindow::closeEvent(QCloseEvent* event) {
    stopEngine();
    QMainWindow::closeEvent(event);
}

void MainWindow::onRefreshTimer() {
    auto tracks = trackManager_.getAllTracks();
    ppiWidget_->updateTracks(tracks);
    tableModel_->updateTracks(tracks);
}

void MainWindow::onTrackCreatedUi(quint32 trackId) {
    alertLog_->addItem(QString("[%1] Track created: id=%2")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")).arg(trackId));
    alertLog_->scrollToBottom();
}

void MainWindow::onTrackLostUi(quint32 trackId) {
    alertLog_->addItem(QString("[%1] Track LOST: id=%2")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")).arg(trackId));
    alertLog_->scrollToBottom();
}

void MainWindow::onThreatLevelChangedUi(quint32 trackId, int newLevel) {
    QString levelStr = (newLevel == 0) ? "LOW" : (newLevel == 1) ? "MEDIUM" : "HIGH";
    alertLog_->addItem(QString("[%1] Threat changed: id=%2 -> %3")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")).arg(trackId).arg(levelStr));
    alertLog_->scrollToBottom();
}
