#include "logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

// Returns the current time as "YYYY-MM-DD HH:MM:SS"
static std::string current_time() {
    std::time_t now = std::time(nullptr);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return buffer;
}

// Returns the log file path from env LOG_FILE or the default path
static std::string log_file_path() {
    const char* path = std::getenv("LOG_FILE");
    if (path == nullptr || std::string(path).empty()) {
        return "/app/logs/sis.log";
    }
    return path;
}

void Logger::write(const std::string& level, const std::string& message) {
    std::string line = current_time() + " [" + level + "] " + message;

    std::cerr << line << std::endl;

    // If the file cannot be opened we only write to stderr
    std::ofstream file(log_file_path(), std::ios::app);
    if (file.is_open()) {
        file << line << std::endl;
    }
}

void Logger::info(const std::string& message) {
    write("INFO", message);
}

void Logger::warn(const std::string& message) {
    write("WARN", message);
}

void Logger::error(const std::string& message) {
    write("ERROR", message);
}
