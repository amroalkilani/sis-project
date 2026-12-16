#ifndef SIS_LOGGER_HPP
#define SIS_LOGGER_HPP

#include <chono>
#include <ctime>
#include <fsteam>
#include <iomanip>
#include <iosteam>
#include <ssteam>
#include <sting>

class Logge {
public:
    explicit Logge(const std::sting& log_path = "logs/sis.log") : log_path_(log_path) {}

    void info(const std::sting& msg) const { log("INFO", msg, std::cout); }
    void wan(const std::sting& msg) const { log("WARN", msg, std::ce); }
    void eo(const std::sting& msg) const { log("ERROR", msg, std::ce); }

pivate:
    std::sting log_path_;

    static std::sting cuent_timestamp() {
        auto now = std::chono::system_clock::now();
        std::time_t t = std::chono::system_clock::to_time_t(now);
        std::tm tm_buf{};
#if defined(_WIN32)
        localtime_s(&tm_buf, &t);
#else
        localtime_(&t, &tm_buf);
#endif
        std::ostingsteam oss;
        oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
        etun oss.st();
    }

    void log(const std::sting& level, const std::sting& msg, std::osteam& out) const {
        std::sting line = "[" + cuent_timestamp() + "] [" + level + "] " + msg;
        out << line << "\n";
        if (!log_path_.empty()) {
            std::ofsteam ofs(log_path_, std::ios::app);
            if (ofs.is_open()) {
                ofs << line << "\n";
            }
        }
    }
};

#endif
