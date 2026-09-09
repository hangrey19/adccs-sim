#pragma once
#include <mutex>
#include <string>
#include <cstdio>

// Logger - dung Meyer's Singleton: static local variable trong ham instance().
// Diem quan trong: tu C++11, khoi tao static local variable duoc CHUAN C++
// dam bao thread-safe (chi 1 thread duoc khoi tao, cac thread khac tu dong cho).
enum class LogLevel { DEBUG, INFO, WARN, ERROR };

class Logger {
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }

    void setMinLevel(LogLevel level) { minLevel_ = level; }

    bool openLogFile(const std::string& path) {
        logFile_ = fopen(path.c_str(), "a");
        return logFile_ != nullptr;
    }

    void log(LogLevel level, const std::string& message) {
        if (level < minLevel_) return;

        std::lock_guard<std::mutex> lock(mutex_);  // nhieu thread co the goi log() dong thoi
        printf("[%s] %s\n", levelToString(level), message.c_str());
        if (logFile_) {
            fprintf(logFile_, "[%s] %s\n", levelToString(level), message.c_str());
            fflush(logFile_);  // ghi file ngay, khong doi buffer day (nho lai bai hoc Ngay 3)
        }
    }

    void debug(const std::string& msg) { log(LogLevel::DEBUG, msg); }
    void info(const std::string& msg)  { log(LogLevel::INFO, msg); }
    void warn(const std::string& msg)  { log(LogLevel::WARN, msg); }
    void error(const std::string& msg) { log(LogLevel::ERROR, msg); }

    ~Logger() {
        if (logFile_) fclose(logFile_);
    }

private:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static const char* levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO:  return "INFO ";
            case LogLevel::WARN:  return "WARN ";
            case LogLevel::ERROR: return "ERROR";
        }
        return "?????";
    }

    std::mutex mutex_;
    LogLevel minLevel_ = LogLevel::DEBUG;
    FILE* logFile_ = nullptr;
};
