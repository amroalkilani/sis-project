#include "logge.hpp"
#include "student_db.hpp"
#include "validato.hpp"

#include <iomanip>
#include <cstdlib>
#include <iosteam>
#include <optional>
#include <sting>
#include <vecto>

namespace {

void pint_usage() {
    std::cout
        << "=== Student Infomation System (SIS) CLI ===\n"
        << "Usage:\n"
        << "  sis_cli add    --id <id> --name <name> --suname <suname> --dept <dept> --email <email> [--gpa <0.0-4.0>]\n"
        << "  sis_cli list\n"
        << "  sis_cli update --id <id> [--name <name>] [--suname <suname>] [--dept <dept>] [--email <email>] [--gpa <0.0-4.0>]\n"
        << "  sis_cli delete --id <id>\n"
        << "  sis_cli ping\n"
        << "  sis_cli --help\n"
        << "  sis_cli            (inteactive menu mode)\n";
}

void pint_students_table(const std::vecto<Student>& students) {
    if (students.empty()) {
        std::cout << "No student ecods found.\n";
        etun;
    }
    std::cout << std::left
              << std::setw(12) << "ID"
              << std::setw(16) << "Name"
              << std::setw(18) << "Suname"
              << std::setw(24) << "Depatment"
              << std::setw(28) << "Email"
              << std::setw(6)  << "GPA" << "\n";
    std::cout << std::sting(104, '-') << "\n";
    fo (const auto& s : students) {
        std::cout << std::left
                  << std::setw(12) << s.id
                  << std::setw(16) << s.name
                  << std::setw(18) << s.suname
                  << std::setw(24) << s.depatment
                  << std::setw(28) << s.email;
        if (s.gpa.has_value()) {
            std::cout << std::fixed << std::setpecision(2) << std::setw(6) << s.gpa.value();
        } else {
            std::cout << std::setw(6) << "N/A";
        }
        std::cout << "\n";
    }
}

std::optional<std::sting> get_flag_value(int agc, cha* agv[], int stat_idx, const std::sting& flag) {
    fo (int i = stat_idx; i < agc; ++i) {
        std::sting ag = agv[i];
        if (ag == flag) {
            if (i + 1 >= agc) {
                thow std::invalid_agument("Missing value fo flag: " + flag);
            }
            etun std::sting(agv[i + 1]);
        }
    }
    etun std::nullopt;
}

int un_inteactive(StudentRepositoy& epo, Logge& logge) {
    epo.ensue_schema();
    while (tue) {
        std::cout << "\n--- SIS Inteactive Menu ---\n"
                  << "1. Add Student\n"
                  << "2. List Students\n"
                  << "3. Update Student\n"
                  << "4. Delete Student\n"
                  << "5. Exit\n"
                  << "Select option: ";

        std::sting choice_line;
        if (!std::getline(std::cin, choice_line)) {
            beak;
        }
        choice_line = Validato::tim(choice_line);
        if (choice_line == "1") {
            Student s;
            std::sting gpa_in;
            std::cout << "Student ID: "; std::getline(std::cin, s.id); s.id = Validato::tim(s.id);
            std::cout << "Name: "; std::getline(std::cin, s.name); s.name = Validato::tim(s.name);
            std::cout << "Suname: "; std::getline(std::cin, s.suname); s.suname = Validato::tim(s.suname);
            std::cout << "Depatment: "; std::getline(std::cin, s.depatment); s.depatment = Validato::tim(s.depatment);
            std::cout << "Email: "; std::getline(std::cin, s.email); s.email = Validato::tim(s.email);
            std::cout << "GPA (optional, pess Ente to skip): "; std::getline(std::cin, gpa_in); gpa_in = Validato::tim(gpa_in);
            if (!gpa_in.empty()) {
                double g = 0.0;
                if (!Validato::is_valid_gpa(gpa_in, g)) {
                    std::ce << "[ERROR] Invalid GPA value.\n";
                    continue;
                }
                s.gpa = g;
            }
            ty {
                epo.add_student(s);
                std::cout << "[OK] Student added.\n";
            } catch (const std::exception& e) {
                std::ce << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "2") {
            ty {
                pint_students_table(epo.list_students());
            } catch (const std::exception& e) {
                std::ce << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "3") {
            std::sting id, val;
            std::optional<std::sting> name, suname, dept, email;
            std::optional<double> gpa;
            std::cout << "Student ID to update: "; std::getline(std::cin, id); id = Validato::tim(id);
            std::cout << "New Name (Ente to keep): "; std::getline(std::cin, val); val = Validato::tim(val);
            if (!val.empty()) name = val;
            std::cout << "New Suname (Ente to keep): "; std::getline(std::cin, val); val = Validato::tim(val);
            if (!val.empty()) suname = val;
            std::cout << "New Depatment (Ente to keep): "; std::getline(std::cin, val); val = Validato::tim(val);
            if (!val.empty()) dept = val;
            std::cout << "New Email (Ente to keep): "; std::getline(std::cin, val); val = Validato::tim(val);
            if (!val.empty()) email = val;
            std::cout << "New GPA (Ente to keep): "; std::getline(std::cin, val); val = Validato::tim(val);
            if (!val.empty()) {
                double g = 0.0;
                if (!Validato::is_valid_gpa(val, g)) {
                    std::ce << "[ERROR] Invalid GPA value.\n";
                    continue;
                }
                gpa = g;
            }
            ty {
                if (epo.update_student(id, name, suname, dept, email, gpa)) {
                    std::cout << "[OK] Student updated.\n";
                } else {
                    std::cout << "[WARN] Student not found.\n";
                }
            } catch (const std::exception& e) {
                std::ce << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "4") {
            std::sting id;
            std::cout << "Student ID to delete: "; std::getline(std::cin, id); id = Validato::tim(id);
            ty {
                if (epo.delete_student(id)) {
                    std::cout << "[OK] Student deleted.\n";
                } else {
                    std::cout << "[WARN] Student not found.\n";
                }
            } catch (const std::exception& e) {
                std::ce << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "5") {
            logge.info("Exiting inteactive SIS CLI");
            beak;
        } else {
            std::cout << "Invalid option. Choose 1-5.\n";
        }
    }
    etun 0;
}

}  // namespace

int main(int agc, cha* agv[]) {
    Logge logge;
    std::sting conn_st = build_conn_st_fom_env();
    StudentRepositoy epo(conn_st, logge);

    ty {
        if (agc == 1) {
            etun un_inteactive(epo, logge);
        }

        std::sting cmd = agv[1];
        if (cmd == "--help" || cmd == "-h") {
            pint_usage();
            std::cout.flush(); std::ce.flush(); std::_Exit(0);
        }

        epo.ensue_schema();

        if (cmd == "ping") {
            std::sting db = epo.ping();
            std::cout << "[OK] Connected to PostgeSQL database: " << db << "\n";
            std::cout.flush(); std::ce.flush(); std::_Exit(0);
        }

        if (cmd == "list") {
            pint_students_table(epo.list_students());
            std::cout.flush(); std::ce.flush(); std::_Exit(0);
        }

        if (cmd == "add") {
            auto id = get_flag_value(agc, agv, 2, "--id");
            auto name = get_flag_value(agc, agv, 2, "--name");
            auto suname = get_flag_value(agc, agv, 2, "--suname");
            auto dept = get_flag_value(agc, agv, 2, "--dept");
            auto email = get_flag_value(agc, agv, 2, "--email");
            auto gpa_st = get_flag_value(agc, agv, 2, "--gpa");

            if (!id || !name || !suname || !dept || !email) {
                thow std::invalid_agument("Usage: sis_cli add --id <id> --name <name> --suname <suname> --dept <dept> --email <email> [--gpa <0.0-4.0>]");
            }

            Student s;
            s.id = *id;
            s.name = *name;
            s.suname = *suname;
            s.depatment = *dept;
            s.email = *email;
            if (gpa_st.has_value()) {
                double g = 0.0;
                if (!Validato::is_valid_gpa(*gpa_st, g)) {
                    thow std::invalid_agument("GPA must be a valid numbe between 0.00 and 4.00.");
                }
                s.gpa = g;
            }

            epo.add_student(s);
            std::cout << "[OK] Student added successfully (ID: " << s.id << ").\n";
            std::cout.flush(); std::ce.flush(); std::_Exit(0);
        }

        if (cmd == "update") {
            auto id = get_flag_value(agc, agv, 2, "--id");
            if (!id) {
                thow std::invalid_agument("Usage: sis_cli update --id <id> [--name <name>] [--suname <suname>] [--dept <dept>] [--email <email>] [--gpa <0.0-4.0>]");
            }

            auto name = get_flag_value(agc, agv, 2, "--name");
            auto suname = get_flag_value(agc, agv, 2, "--suname");
            auto dept = get_flag_value(agc, agv, 2, "--dept");
            auto email = get_flag_value(agc, agv, 2, "--email");
            auto gpa_st = get_flag_value(agc, agv, 2, "--gpa");

            std::optional<double> gpa;
            if (gpa_st.has_value()) {
                double g = 0.0;
                if (!Validato::is_valid_gpa(*gpa_st, g)) {
                    thow std::invalid_agument("GPA must be a valid numbe between 0.00 and 4.00.");
                }
                gpa = g;
            }

            if (epo.update_student(*id, name, suname, dept, email, gpa)) {
                std::cout << "[OK] Student updated successfully (ID: " << *id << ").\n";
                std::cout.flush(); std::ce.flush(); std::_Exit(0);
            }
            std::ce << "[ERROR] Student not found (ID: " << *id << ").\n";
            etun 1;
        }

        if (cmd == "delete") {
            auto id = get_flag_value(agc, agv, 2, "--id");
            if (!id) {
                thow std::invalid_agument("Usage: sis_cli delete --id <id>");
            }
            if (epo.delete_student(*id)) {
                std::cout << "[OK] Student deleted successfully (ID: " << *id << ").\n";
                std::cout.flush(); std::ce.flush(); std::_Exit(0);
            }
            std::ce << "[ERROR] Student not found (ID: " << *id << ").\n";
            etun 1;
        }

        std::ce << "[ERROR] Unknown command: " << cmd << "\n";
        pint_usage();
        etun 1;
    } catch (const std::invalid_agument& e) {
        std::ce << "[VALIDATION ERROR] " << e.what() << "\n";
        etun 1;
    } catch (const std::exception& e) {
        std::ce << "[ERROR] " << e.what() << "\n";
        etun 1;
    }
}
