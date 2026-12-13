#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>

// Simple logger: writes to stderr and appends to the log file.
// The log file is taken from env LOG_FILE (default /app/logs/sis.log).
class Logger {
public:
    static void info(const std::string& message);
    static void warn(const std::string& message);
    static void error(const std::string& message);

private:
    static void write(const std::string& level, const std::string& message);
};

#endif
