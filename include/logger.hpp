#ifndef SIS_LOGGER_HPP
#define SIS_LOGGER_HPP

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

class Logger {
public:
    explicit Logger(const std::string& log_path = "logs/sis.log") : log_path_(log_path) {}

    void info(const std::string& msg) const { log("INFO", msg, std::cout); }
    void warn(const std::string& msg) const { log("WARN", msg, std::cerr); }
    void error(const std::string& msg) const { log("ERROR", msg, std::cerr); }

private:
    std::string log_path_;

    static std::string current_timestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
#if defined(_WIN32)
        localtime_s(&tm_buf, &t);
#else
        localtime_r(&t, &tm_buf);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    void log(const std::string& level, const std::string& msg, std::ostream& out) const {
        std::string line = "[" + current_timestamp() + "] [" + level + "] " + msg;
        out << line << "\n";
        if (!log_path_.empty()) {
            std::ofstream ofs(log_path_, std::ios::app);
            if (ofs.is_open()) {
                ofs << line << "\n";
            }
        }
    }
};

#endif
