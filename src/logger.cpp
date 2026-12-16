// logger.cpp - simple file logger (see logger.hpp).
#include "logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <utility>

namespace sis {

Logger::Logger(std::string path) : path_(std::move(path)) {}

void Logger::info(const std::string& message) const { write("INFO", message); }

void Logger::error(const std::string& message) const { write("ERROR", message); }

std::string Logger::path_from_env() {
    const char* value = std::getenv("LOG_FILE");
    return (value != nullptr && *value != '\0') ? value : "/tmp/sis.log";
}

void Logger::write(const char* level, const std::string& message) const {
    // A logging problem must never stop the program, so errors are ignored here
    std::ofstream file(path_, std::ios::app);
    if (!file) {
        return;
    }
    const std::time_t now = std::time(nullptr);
    std::tm utc{};
    gmtime_r(&now, &utc);
    char stamp[32];
    std::strftime(stamp, sizeof(stamp), "%Y-%m-%dT%H:%M:%SZ", &utc);
    file << stamp << " [" << level << "] " << message << '\n';
}

}  // namespace sis
