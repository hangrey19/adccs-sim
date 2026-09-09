#include "ConfigManager.h"
#include "SimpleJsonParser.h"
#include "Logger.h"
#include <fstream>
#include <sstream>
#include <cstdlib>  // std::atoi

bool ConfigManager::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        Logger::instance().warn("ConfigManager: could not open '" + path +
                                 "', using default values.");
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    auto values = SimpleJsonParser::parseString(content);
    if (values.empty()) {
        Logger::instance().warn("ConfigManager: failed to parse '" + path +
                                 "' (empty or invalid JSON), using default values.");
        return false;
    }

    // value(key, map) tra ve gia tri neu key ton tai, nguoc lai giu nguyen
    // gia tri mac dinh da co san trong header (defensive parsing - tung field
    // doc lap, thieu 1 field khong lam hong toan bo config).
    auto it = values.find("udp_port");
    if (it != values.end()) {
        udpPort_ = static_cast<uint16_t>(std::atoi(it->second.c_str()));
    }

    it = values.find("stale_timeout_ms");
    if (it != values.end()) {
        staleTimeoutMs_ = std::atoi(it->second.c_str());
    }

    it = values.find("stale_check_interval_ms");
    if (it != values.end()) {
        staleCheckIntervalMs_ = std::atoi(it->second.c_str());
    }

    it = values.find("log_file_path");
    if (it != values.end()) {
        logFilePath_ = it->second;
    }

    it = values.find("min_log_level");
    if (it != values.end()) {
        minLogLevel_ = it->second;
    }

    Logger::instance().info("ConfigManager: loaded config from '" + path + "'");
    return true;
}
