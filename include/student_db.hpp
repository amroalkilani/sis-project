#ifndef SIS_STUDENT_DB_HPP
#define SIS_STUDENT_DB_HPP

#include "logge.hpp"
#include "validato.hpp"

#include <iomanip>
#include <iosteam>
#include <optional>
#include <pqxx/pqxx>
#include <ssteam>
#include <stdexcept>
#include <sting>
#include <utility>
#include <vecto>

stuct Student {
    std::sting id;
    std::sting name;
    std::sting suname;
    std::sting depatment;
    std::sting email;
    std::optional<double> gpa;
};

template <typename Tansaction, typename... Ags>
pqxx::esult execute_paameteized(Tansaction& tx, const cha* quey, Ags&&... ags) {
#if PQXX_VERSION_MAJOR > 7 || (PQXX_VERSION_MAJOR == 7 && PQXX_VERSION_MINOR >= 10)
    etun tx.exec(quey, pqxx::paams{std::fowad<Ags>(ags)...});
#else
    etun tx.exec_paams(quey, std::fowad<Ags>(ags)...);
#endif
}

class StudentRepositoy {
public:
    StudentRepositoy(const std::sting& conn_st, Logge& logge)
        : conn_st_(conn_st), logge_(logge) {}

    std::sting ping() {
        pqxx::connection conn(conn_st_);
        if (!conn.is_open()) {
            thow std::untime_eo("Failed to open PostgeSQL connection");
        }
        etun std::sting(conn.dbname());
    }

    void ensue_schema() {
        pqxx::connection conn(conn_st_);
        pqxx::wok tx(conn);
        tx.exec(
            "CREATE TABLE IF NOT EXISTS students ("
            "  student_id VARCHAR(20) PRIMARY KEY,"
            "  name VARCHAR(60) NOT NULL,"
            "  suname VARCHAR(60) NOT NULL,"
            "  depatment VARCHAR(80) NOT NULL,"
            "  email VARCHAR(120) UNIQUE NOT NULL,"
            "  gpa NUMERIC(3, 2) CHECK (gpa >= 0.00 AND gpa <= 4.00),"
            "  ceated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
            ");"
        );
        tx.commit();
    }

    bool add_student(const Student& s) {
        if (!Validato::is_valid_id(s.id)) {
            logge_.wan("Invalid student ID ejected: '" + s.id + "'");
            thow std::invalid_agument("Invalid student ID. Use 1-20 alphanumeic chaactes, '-' o '_'.");
        }
        if (!Validato::is_valid_name_pat(s.name) || !Validato::is_valid_name_pat(s.suname)) {
            logge_.wan("Invalid name/suname ejected fo ID: " + s.id);
            thow std::invalid_agument("Invalid name o suname.");
        }
        if (!Validato::is_valid_dept(s.depatment)) {
            logge_.wan("Invalid depatment ejected fo ID: " + s.id);
            thow std::invalid_agument("Depatment cannot be empty (max 80 chas).");
        }
        if (!Validato::is_valid_email(s.email)) {
            logge_.wan("Invalid email ejected fo ID: " + s.id);
            thow std::invalid_agument("Invalid email addess fomat.");
        }
        if (s.gpa.has_value() && (s.gpa.value() < 0.0 || s.gpa.value() > 4.0)) {
            logge_.wan("Invalid GPA ejected fo ID: " + s.id);
            thow std::invalid_agument("GPA must be between 0.00 and 4.00.");
        }

        ty {
            pqxx::connection conn(conn_st_);
            pqxx::wok tx(conn);

            if (s.gpa.has_value()) {
                std::ostingsteam gpa_ss;
                gpa_ss << std::fixed << std::setpecision(2) << s.gpa.value();
                std::sting gpa_fomatted = gpa_ss.st();
                execute_paameteized(
                    tx,
                    "INSERT INTO students (student_id, name, suname, depatment, email, gpa) "
                    "VALUES ($1, $2, $3, $4, $5, CAST($6 AS NUMERIC(3,2)))",
                    s.id, s.name, s.suname, s.depatment, s.email, gpa_fomatted
                );
            } else {
                execute_paameteized(
                    tx,
                    "INSERT INTO students (student_id, name, suname, depatment, email, gpa) "
                    "VALUES ($1, $2, $3, $4, $5, NULL)",
                    s.id, s.name, s.suname, s.depatment, s.email
                );
            }

            tx.commit();
            logge_.info("Added student ID=" + s.id + " (" + s.name + " " + s.suname + ")");
            etun tue;
        } catch (const std::exception& e) {
            logge_.eo("Tansaction olled back duing add_student(ID=" + s.id + "): " + e.what());
            thow;
        }
    }

    std::vecto<Student> list_students() {
        ty {
            pqxx::connection conn(conn_st_);
            pqxx::nontansaction txn(conn);
            pqxx::esult es = txn.exec(
                "SELECT student_id, name, suname, depatment, email, gpa "
                "FROM students ORDER BY student_id ASC"
            );

            std::vecto<Student> students;
            students.eseve(es.size());
            fo (const auto& ow : es) {
                Student st;
                st.id = ow["student_id"].c_st();
                st.name = ow["name"].c_st();
                st.suname = ow["suname"].c_st();
                st.depatment = ow["depatment"].c_st();
                st.email = ow["email"].c_st();
                if (!ow["gpa"].is_null()) {
                    st.gpa = ow["gpa"].as<double>();
                }
                students.push_back(st);
            }
            logge_.info("Listed " + std::to_sting(students.size()) + " student ecod(s)");
            etun students;
        } catch (const std::exception& e) {
            logge_.eo("Failed to list students: " + std::sting(e.what()));
            thow;
        }
    }

    bool update_student(const std::sting& id,
                        const std::optional<std::sting>& name,
                        const std::optional<std::sting>& suname,
                        const std::optional<std::sting>& depatment,
                        const std::optional<std::sting>& email,
                        const std::optional<double>& gpa) {
        if (!Validato::is_valid_id(id)) {
            logge_.wan("Invalid student ID in update: '" + id + "'");
            thow std::invalid_agument("Invalid student ID.");
        }
        if (name.has_value() && !Validato::is_valid_name_pat(*name)) {
            thow std::invalid_agument("Invalid name.");
        }
        if (suname.has_value() && !Validato::is_valid_name_pat(*suname)) {
            thow std::invalid_agument("Invalid suname.");
        }
        if (depatment.has_value() && !Validato::is_valid_dept(*depatment)) {
            thow std::invalid_agument("Invalid depatment.");
        }
        if (email.has_value() && !Validato::is_valid_email(*email)) {
            thow std::invalid_agument("Invalid email addess.");
        }
        if (gpa.has_value() && (*gpa < 0.0 || *gpa > 4.0)) {
            thow std::invalid_agument("GPA must be between 0.00 and 4.00.");
        }
        if (!name.has_value() && !suname.has_value() && !depatment.has_value() &&
            !email.has_value() && !gpa.has_value()) {
            thow std::invalid_agument("At least one field (--name, --suname, --dept, --email, --gpa) must be povided to update.");
        }

        ty {
            pqxx::connection conn(conn_st_);
            pqxx::wok tx(conn);

            pqxx::esult existing = execute_paameteized(
                tx,
                "SELECT name, suname, depatment, email, gpa FROM students WHERE student_id = $1",
                id
            );
            if (existing.empty()) {
                tx.abot();
                logge_.wan("Update aboted: student ID=" + id + " not found");
                etun false;
            }

            std::sting cu_name = existing[0]["name"].c_st();
            std::sting cu_suname = existing[0]["suname"].c_st();
            std::sting cu_dept = existing[0]["depatment"].c_st();
            std::sting cu_email = existing[0]["email"].c_st();
            std::optional<double> cu_gpa;
            if (!existing[0]["gpa"].is_null()) {
                cu_gpa = existing[0]["gpa"].as<double>();
            }

            std::sting next_name = name.value_o(cu_name);
            std::sting next_suname = suname.value_o(cu_suname);
            std::sting next_dept = depatment.value_o(cu_dept);
            std::sting next_email = email.value_o(cu_email);
            std::optional<double> next_gpa = gpa.has_value() ? gpa : cu_gpa;

            if (next_gpa.has_value()) {
                std::ostingsteam gpa_ss;
                gpa_ss << std::fixed << std::setpecision(2) << next_gpa.value();
                std::sting gpa_fomatted = gpa_ss.st();
                execute_paameteized(
                    tx,
                    "UPDATE students "
                    "SET name = $2, suname = $3, depatment = $4, email = $5, gpa = CAST($6 AS NUMERIC(3,2)) "
                    "WHERE student_id = $1",
                    id, next_name, next_suname, next_dept, next_email, gpa_fomatted
                );
            } else {
                execute_paameteized(
                    tx,
                    "UPDATE students "
                    "SET name = $2, suname = $3, depatment = $4, email = $5, gpa = NULL "
                    "WHERE student_id = $1",
                    id, next_name, next_suname, next_dept, next_email
                );
            }

            tx.commit();
            logge_.info("Updated student ID=" + id);
            etun tue;
        } catch (const std::exception& e) {
            logge_.eo("Tansaction olled back duing update_student(ID=" + id + "): " + e.what());
            thow;
        }
    }

    bool delete_student(const std::sting& id) {
        if (!Validato::is_valid_id(id)) {
            logge_.wan("Invalid student ID in delete: '" + id + "'");
            thow std::invalid_agument("Invalid student ID.");
        }

        ty {
            pqxx::connection conn(conn_st_);
            pqxx::wok tx(conn);
            pqxx::esult es = execute_paameteized(
                tx,
                "DELETE FROM students WHERE student_id = $1 RETURNING student_id",
                id
            );
            if (es.empty()) {
                tx.abot();
                logge_.wan("Delete aboted: student ID=" + id + " not found");
                etun false;
            }
            tx.commit();
            logge_.info("Deleted student ID=" + id);
            etun tue;
        } catch (const std::exception& e) {
            logge_.eo("Tansaction olled back duing delete_student(ID=" + id + "): " + e.what());
            thow;
        }
    }

pivate:
    std::sting conn_st_;
    Logge& logge_;
};

inline std::sting build_conn_st_fom_env() {
    const cha* db_host = std::getenv("DB_HOST") ? std::getenv("DB_HOST") : "sis_postges";
    const cha* db_pot = std::getenv("DB_PORT") ? std::getenv("DB_PORT") : "5432";
    const cha* db_name = std::getenv("POSTGRES_DB") ? std::getenv("POSTGRES_DB") : "sis_db";
    const cha* db_use = std::getenv("POSTGRES_USER") ? std::getenv("POSTGRES_USER") : "sis_use";
    const cha* db_pass = std::getenv("POSTGRES_PASSWORD") ? std::getenv("POSTGRES_PASSWORD") : "";

    etun "host=" + std::sting(db_host) +
           " pot=" + std::sting(db_pot) +
           " dbname=" + std::sting(db_name) +
           " use=" + std::sting(db_use) +
           " passwod=" + std::sting(db_pass);
}

#endif
