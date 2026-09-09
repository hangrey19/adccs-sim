#pragma once
#include <cstdint>
#include <string>

class ConfigManager {
public:
    static ConfigManager& instance() {
        static ConfigManager inst;
        return inst;
    }

    // Doc config tu file JSON. Tra ve false neu file khong ton tai/loi parse -
    // trong truong hop do, cac gia tri MAC DINH (dat san trong class) van duoc
    // giu nguyen, chuong trinh van chay duoc (khong crash vi thieu config).
    bool loadFromFile(const std::string& path);

    uint16_t getUdpPort() const { return udpPort_; }
    int getStaleTimeoutMs() const { return staleTimeoutMs_; }
    int getStaleCheckIntervalMs() const { return staleCheckIntervalMs_; }
    std::string getLogFilePath() const { return logFilePath_; }
    std::string getMinLogLevel() const { return minLogLevel_; }

private:
    ConfigManager() = default;
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    // Gia tri mac dinh - dung khi file config khong co hoac thieu field nao do.
    uint16_t udpPort_ = 9999;
    int staleTimeoutMs_ = 2000;
    int staleCheckIntervalMs_ = 500;
    std::string logFilePath_ = "";       // rong = khong ghi file, chi in console
    std::string minLogLevel_ = "INFO";
};
