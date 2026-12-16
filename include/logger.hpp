// logger.hpp - appends one line per operation or error to a log file.
#pragma once

#include <string>

namespace sis {

class Logger {
public:
    explicit Logger(std::string path);

    void info(const std::string& message) const;
    void error(const std::string& message) const;

    // LOG_FILE environment variable, or /tmp/sis.log when it is not set
    static std::string path_from_env();

private:
    void write(const char* level, const std::string& message) const;

    std::string path_;
};

}  // namespace sis
