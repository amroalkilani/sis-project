#include <cstdlib>
#include <iostream>
#include <pqxx/pqxx>

int main() {
    const char* db_host = std::getenv("DB_HOST") ? std::getenv("DB_HOST") : "sis_postgres";
    const char* db_name = std::getenv("POSTGRES_DB") ? std::getenv("POSTGRES_DB") : "sis_db";
    const char* db_user = std::getenv("POSTGRES_USER") ? std::getenv("POSTGRES_USER") : "sis_user";
    const char* db_pass = std::getenv("POSTGRES_PASSWORD") ? std::getenv("POSTGRES_PASSWORD") : "";

    std::cout << "=== Student Information System (SIS) CLI - Week 2 Build ===" << std::endl;
    try {
        std::string conn_str = "host=" + std::string(db_host) +
                               " dbname=" + std::string(db_name) +
                               " user=" + std::string(db_user) +
                               " password=" + std::string(db_pass);
        pqxx::connection conn(conn_str);
        if (conn.is_open()) {
            std::cout << "[OK] Connected to PostgreSQL database: " << conn.dbname() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] Database connection failed: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
