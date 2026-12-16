#ifndef SIS_STUDENT_DB_HPP
#define SIS_STUDENT_DB_HPP

#include "logger.hpp"
#include "validator.hpp"

#include <iomanip>
#include <iostream>
#include <optional>
#include <pqxx/pqxx>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Student {
    std::string id;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
    std::optional<double> gpa;
};

template <typename Transaction, typename... Args>
pqxx::result execute_parameterized(Transaction& tx, const char* query, Args&&... args) {
#if PQXX_VERSION_MAJOR > 7 || (PQXX_VERSION_MAJOR == 7 && PQXX_VERSION_MINOR >= 10)
    return tx.exec(query, pqxx::params{std::forward<Args>(args)...});
#else
    return tx.exec_params(query, std::forward<Args>(args)...);
#endif
}

class StudentRepository {
public:
    StudentRepository(const std::string& conn_str, Logger& logger)
        : conn_str_(conn_str), logger_(logger) {}

    std::string ping() {
        pqxx::connection conn(conn_str_);
        if (!conn.is_open()) {
            throw std::runtime_error("Failed to open PostgreSQL connection");
        }
        return std::string(conn.dbname());
    }

    void ensure_schema() {
        pqxx::connection conn(conn_str_);
        pqxx::work tx(conn);
        tx.exec(
            "CREATE TABLE IF NOT EXISTS students ("
            "  student_id VARCHAR(20) PRIMARY KEY,"
            "  name VARCHAR(60) NOT NULL,"
            "  surname VARCHAR(60) NOT NULL,"
            "  department VARCHAR(80) NOT NULL,"
            "  email VARCHAR(120) UNIQUE NOT NULL,"
            "  gpa NUMERIC(3, 2) CHECK (gpa >= 0.00 AND gpa <= 4.00),"
            "  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
            ");"
        );
        tx.commit();
    }

    bool add_student(const Student& s) {
        if (!Validator::is_valid_id(s.id)) {
            logger_.warn("Invalid student ID rejected: '" + s.id + "'");
            throw std::invalid_argument("Invalid student ID. Use 1-20 alphanumeric characters, '-' or '_'.");
        }
        if (!Validator::is_valid_name_part(s.name) || !Validator::is_valid_name_part(s.surname)) {
            logger_.warn("Invalid name/surname rejected for ID: " + s.id);
            throw std::invalid_argument("Invalid name or surname.");
        }
        if (!Validator::is_valid_dept(s.department)) {
            logger_.warn("Invalid department rejected for ID: " + s.id);
            throw std::invalid_argument("Department cannot be empty (max 80 chars).");
        }
        if (!Validator::is_valid_email(s.email)) {
            logger_.warn("Invalid email rejected for ID: " + s.id);
            throw std::invalid_argument("Invalid email address format.");
        }
        if (s.gpa.has_value() && (s.gpa.value() < 0.0 || s.gpa.value() > 4.0)) {
            logger_.warn("Invalid GPA rejected for ID: " + s.id);
            throw std::invalid_argument("GPA must be between 0.00 and 4.00.");
        }

        try {
            pqxx::connection conn(conn_str_);
            pqxx::work tx(conn);

            if (s.gpa.has_value()) {
                std::ostringstream gpa_ss;
                gpa_ss << std::fixed << std::setprecision(2) << s.gpa.value();
                std::string gpa_formatted = gpa_ss.str();
                execute_parameterized(
                    tx,
                    "INSERT INTO students (student_id, name, surname, department, email, gpa) "
                    "VALUES ($1, $2, $3, $4, $5, CAST($6 AS NUMERIC(3,2)))",
                    s.id, s.name, s.surname, s.department, s.email, gpa_formatted
                );
            } else {
                execute_parameterized(
                    tx,
                    "INSERT INTO students (student_id, name, surname, department, email, gpa) "
                    "VALUES ($1, $2, $3, $4, $5, NULL)",
                    s.id, s.name, s.surname, s.department, s.email
                );
            }

            tx.commit();
            logger_.info("Added student ID=" + s.id + " (" + s.name + " " + s.surname + ")");
            return true;
        } catch (const std::exception& e) {
            logger_.error("Transaction rolled back during add_student(ID=" + s.id + "): " + e.what());
            throw;
        }
    }

    std::vector<Student> list_students() {
        try {
            pqxx::connection conn(conn_str_);
            pqxx::nontransaction txn(conn);
            pqxx::result res = txn.exec(
                "SELECT student_id, name, surname, department, email, gpa "
                "FROM students ORDER BY student_id ASC"
            );

            std::vector<Student> students;
            students.reserve(res.size());
            for (const auto& row : res) {
                Student st;
                st.id = row["student_id"].c_str();
                st.name = row["name"].c_str();
                st.surname = row["surname"].c_str();
                st.department = row["department"].c_str();
                st.email = row["email"].c_str();
                if (!row["gpa"].is_null()) {
                    st.gpa = row["gpa"].as<double>();
                }
                students.push_back(st);
            }
            logger_.info("Listed " + std::to_string(students.size()) + " student record(s)");
            return students;
        } catch (const std::exception& e) {
            logger_.error("Failed to list students: " + std::string(e.what()));
            throw;
        }
    }

    bool update_student(const std::string& id,
                        const std::optional<std::string>& name,
                        const std::optional<std::string>& surname,
                        const std::optional<std::string>& department,
                        const std::optional<std::string>& email,
                        const std::optional<double>& gpa) {
        if (!Validator::is_valid_id(id)) {
            logger_.warn("Invalid student ID in update: '" + id + "'");
            throw std::invalid_argument("Invalid student ID.");
        }
        if (name.has_value() && !Validator::is_valid_name_part(*name)) {
            throw std::invalid_argument("Invalid name.");
        }
        if (surname.has_value() && !Validator::is_valid_name_part(*surname)) {
            throw std::invalid_argument("Invalid surname.");
        }
        if (department.has_value() && !Validator::is_valid_dept(*department)) {
            throw std::invalid_argument("Invalid department.");
        }
        if (email.has_value() && !Validator::is_valid_email(*email)) {
            throw std::invalid_argument("Invalid email address.");
        }
        if (gpa.has_value() && (*gpa < 0.0 || *gpa > 4.0)) {
            throw std::invalid_argument("GPA must be between 0.00 and 4.00.");
        }
        if (!name.has_value() && !surname.has_value() && !department.has_value() &&
            !email.has_value() && !gpa.has_value()) {
            throw std::invalid_argument("At least one field (--name, --surname, --dept, --email, --gpa) must be provided to update.");
        }

        try {
            pqxx::connection conn(conn_str_);
            pqxx::work tx(conn);

            pqxx::result existing = execute_parameterized(
                tx,
                "SELECT name, surname, department, email, gpa FROM students WHERE student_id = $1",
                id
            );
            if (existing.empty()) {
                tx.abort();
                logger_.warn("Update aborted: student ID=" + id + " not found");
                return false;
            }

            std::string cur_name = existing[0]["name"].c_str();
            std::string cur_surname = existing[0]["surname"].c_str();
            std::string cur_dept = existing[0]["department"].c_str();
            std::string cur_email = existing[0]["email"].c_str();
            std::optional<double> cur_gpa;
            if (!existing[0]["gpa"].is_null()) {
                cur_gpa = existing[0]["gpa"].as<double>();
            }

            std::string next_name = name.value_or(cur_name);
            std::string next_surname = surname.value_or(cur_surname);
            std::string next_dept = department.value_or(cur_dept);
            std::string next_email = email.value_or(cur_email);
            std::optional<double> next_gpa = gpa.has_value() ? gpa : cur_gpa;

            if (next_gpa.has_value()) {
                std::ostringstream gpa_ss;
                gpa_ss << std::fixed << std::setprecision(2) << next_gpa.value();
                std::string gpa_formatted = gpa_ss.str();
                execute_parameterized(
                    tx,
                    "UPDATE students "
                    "SET name = $2, surname = $3, department = $4, email = $5, gpa = CAST($6 AS NUMERIC(3,2)) "
                    "WHERE student_id = $1",
                    id, next_name, next_surname, next_dept, next_email, gpa_formatted
                );
            } else {
                execute_parameterized(
                    tx,
                    "UPDATE students "
                    "SET name = $2, surname = $3, department = $4, email = $5, gpa = NULL "
                    "WHERE student_id = $1",
                    id, next_name, next_surname, next_dept, next_email
                );
            }

            tx.commit();
            logger_.info("Updated student ID=" + id);
            return true;
        } catch (const std::exception& e) {
            logger_.error("Transaction rolled back during update_student(ID=" + id + "): " + e.what());
            throw;
        }
    }

    bool delete_student(const std::string& id) {
        if (!Validator::is_valid_id(id)) {
            logger_.warn("Invalid student ID in delete: '" + id + "'");
            throw std::invalid_argument("Invalid student ID.");
        }

        try {
            pqxx::connection conn(conn_str_);
            pqxx::work tx(conn);
            pqxx::result res = execute_parameterized(
                tx,
                "DELETE FROM students WHERE student_id = $1 RETURNING student_id",
                id
            );
            if (res.empty()) {
                tx.abort();
                logger_.warn("Delete aborted: student ID=" + id + " not found");
                return false;
            }
            tx.commit();
            logger_.info("Deleted student ID=" + id);
            return true;
        } catch (const std::exception& e) {
            logger_.error("Transaction rolled back during delete_student(ID=" + id + "): " + e.what());
            throw;
        }
    }

private:
    std::string conn_str_;
    Logger& logger_;
};

inline std::string build_conn_str_from_env() {
    const char* db_host = std::getenv("DB_HOST") ? std::getenv("DB_HOST") : "sis_postgres";
    const char* db_port = std::getenv("DB_PORT") ? std::getenv("DB_PORT") : "5432";
    const char* db_name = std::getenv("POSTGRES_DB") ? std::getenv("POSTGRES_DB") : "sis_db";
    const char* db_user = std::getenv("POSTGRES_USER") ? std::getenv("POSTGRES_USER") : "sis_user";
    const char* db_pass = std::getenv("POSTGRES_PASSWORD") ? std::getenv("POSTGRES_PASSWORD") : "";

    return "host=" + std::string(db_host) +
           " port=" + std::string(db_port) +
           " dbname=" + std::string(db_name) +
           " user=" + std::string(db_user) +
           " password=" + std::string(db_pass);
}

#endif
