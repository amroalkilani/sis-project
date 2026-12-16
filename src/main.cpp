#include "logger.hpp"
#include "student_db.hpp"
#include "validator.hpp"

#include <iomanip>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace {

void print_usage() {
    std::cout
        << "=== Student Information System (SIS) CLI ===\n"
        << "Usage:\n"
        << "  sis_cli add    --id <id> --name <name> --surname <surname> --dept <dept> --email <email> [--gpa <0.0-4.0>]\n"
        << "  sis_cli list\n"
        << "  sis_cli update --id <id> [--name <name>] [--surname <surname>] [--dept <dept>] [--email <email>] [--gpa <0.0-4.0>]\n"
        << "  sis_cli delete --id <id>\n"
        << "  sis_cli ping\n"
        << "  sis_cli --help\n"
        << "  sis_cli            (interactive menu mode)\n";
}

void print_students_table(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No student records found.\n";
        return;
    }
    std::cout << std::left
              << std::setw(12) << "ID"
              << std::setw(16) << "Name"
              << std::setw(18) << "Surname"
              << std::setw(24) << "Department"
              << std::setw(28) << "Email"
              << std::setw(6)  << "GPA" << "\n";
    std::cout << std::string(104, '-') << "\n";
    for (const auto& s : students) {
        std::cout << std::left
                  << std::setw(12) << s.id
                  << std::setw(16) << s.name
                  << std::setw(18) << s.surname
                  << std::setw(24) << s.department
                  << std::setw(28) << s.email;
        if (s.gpa.has_value()) {
            std::cout << std::fixed << std::setprecision(2) << std::setw(6) << s.gpa.value();
        } else {
            std::cout << std::setw(6) << "N/A";
        }
        std::cout << "\n";
    }
}

std::optional<std::string> get_flag_value(int argc, char* argv[], int start_idx, const std::string& flag) {
    for (int i = start_idx; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == flag) {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Missing value for flag: " + flag);
            }
            return std::string(argv[i + 1]);
        }
    }
    return std::nullopt;
}

int run_interactive(StudentRepository& repo, Logger& logger) {
    repo.ensure_schema();
    while (true) {
        std::cout << "\n--- SIS Interactive Menu ---\n"
                  << "1. Add Student\n"
                  << "2. List Students\n"
                  << "3. Update Student\n"
                  << "4. Delete Student\n"
                  << "5. Exit\n"
                  << "Select option: ";

        std::string choice_line;
        if (!std::getline(std::cin, choice_line)) {
            break;
        }
        choice_line = Validator::trim(choice_line);
        if (choice_line == "1") {
            Student s;
            std::string gpa_in;
            std::cout << "Student ID: "; std::getline(std::cin, s.id); s.id = Validator::trim(s.id);
            std::cout << "Name: "; std::getline(std::cin, s.name); s.name = Validator::trim(s.name);
            std::cout << "Surname: "; std::getline(std::cin, s.surname); s.surname = Validator::trim(s.surname);
            std::cout << "Department: "; std::getline(std::cin, s.department); s.department = Validator::trim(s.department);
            std::cout << "Email: "; std::getline(std::cin, s.email); s.email = Validator::trim(s.email);
            std::cout << "GPA (optional, press Enter to skip): "; std::getline(std::cin, gpa_in); gpa_in = Validator::trim(gpa_in);
            if (!gpa_in.empty()) {
                double g = 0.0;
                if (!Validator::is_valid_gpa(gpa_in, g)) {
                    std::cerr << "[ERROR] Invalid GPA value.\n";
                    continue;
                }
                s.gpa = g;
            }
            try {
                repo.add_student(s);
                std::cout << "[OK] Student added.\n";
            } catch (const std::exception& e) {
                std::cerr << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "2") {
            try {
                print_students_table(repo.list_students());
            } catch (const std::exception& e) {
                std::cerr << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "3") {
            std::string id, val;
            std::optional<std::string> name, surname, dept, email;
            std::optional<double> gpa;
            std::cout << "Student ID to update: "; std::getline(std::cin, id); id = Validator::trim(id);
            std::cout << "New Name (Enter to keep): "; std::getline(std::cin, val); val = Validator::trim(val);
            if (!val.empty()) name = val;
            std::cout << "New Surname (Enter to keep): "; std::getline(std::cin, val); val = Validator::trim(val);
            if (!val.empty()) surname = val;
            std::cout << "New Department (Enter to keep): "; std::getline(std::cin, val); val = Validator::trim(val);
            if (!val.empty()) dept = val;
            std::cout << "New Email (Enter to keep): "; std::getline(std::cin, val); val = Validator::trim(val);
            if (!val.empty()) email = val;
            std::cout << "New GPA (Enter to keep): "; std::getline(std::cin, val); val = Validator::trim(val);
            if (!val.empty()) {
                double g = 0.0;
                if (!Validator::is_valid_gpa(val, g)) {
                    std::cerr << "[ERROR] Invalid GPA value.\n";
                    continue;
                }
                gpa = g;
            }
            try {
                if (repo.update_student(id, name, surname, dept, email, gpa)) {
                    std::cout << "[OK] Student updated.\n";
                } else {
                    std::cout << "[WARN] Student not found.\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "4") {
            std::string id;
            std::cout << "Student ID to delete: "; std::getline(std::cin, id); id = Validator::trim(id);
            try {
                if (repo.delete_student(id)) {
                    std::cout << "[OK] Student deleted.\n";
                } else {
                    std::cout << "[WARN] Student not found.\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "[ERROR] " << e.what() << "\n";
            }
        } else if (choice_line == "5") {
            logger.info("Exiting interactive SIS CLI");
            break;
        } else {
            std::cout << "Invalid option. Choose 1-5.\n";
        }
    }
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    Logger logger;
    std::string conn_str = build_conn_str_from_env();
    StudentRepository repo(conn_str, logger);

    try {
        if (argc == 1) {
            return run_interactive(repo, logger);
        }

        std::string cmd = argv[1];
        if (cmd == "--help" || cmd == "-h") {
            print_usage();
            std::cout.flush(); std::cerr.flush(); std::_Exit(0);
        }

        repo.ensure_schema();

        if (cmd == "ping") {
            std::string db = repo.ping();
            std::cout << "[OK] Connected to PostgreSQL database: " << db << "\n";
            std::cout.flush(); std::cerr.flush(); std::_Exit(0);
        }

        if (cmd == "list") {
            print_students_table(repo.list_students());
            std::cout.flush(); std::cerr.flush(); std::_Exit(0);
        }

        if (cmd == "add") {
            auto id = get_flag_value(argc, argv, 2, "--id");
            auto name = get_flag_value(argc, argv, 2, "--name");
            auto surname = get_flag_value(argc, argv, 2, "--surname");
            auto dept = get_flag_value(argc, argv, 2, "--dept");
            auto email = get_flag_value(argc, argv, 2, "--email");
            auto gpa_str = get_flag_value(argc, argv, 2, "--gpa");

            if (!id || !name || !surname || !dept || !email) {
                throw std::invalid_argument("Usage: sis_cli add --id <id> --name <name> --surname <surname> --dept <dept> --email <email> [--gpa <0.0-4.0>]");
            }

            Student s;
            s.id = *id;
            s.name = *name;
            s.surname = *surname;
            s.department = *dept;
            s.email = *email;
            if (gpa_str.has_value()) {
                double g = 0.0;
                if (!Validator::is_valid_gpa(*gpa_str, g)) {
                    throw std::invalid_argument("GPA must be a valid number between 0.00 and 4.00.");
                }
                s.gpa = g;
            }

            repo.add_student(s);
            std::cout << "[OK] Student added successfully (ID: " << s.id << ").\n";
            std::cout.flush(); std::cerr.flush(); std::_Exit(0);
        }

        if (cmd == "update") {
            auto id = get_flag_value(argc, argv, 2, "--id");
            if (!id) {
                throw std::invalid_argument("Usage: sis_cli update --id <id> [--name <name>] [--surname <surname>] [--dept <dept>] [--email <email>] [--gpa <0.0-4.0>]");
            }

            auto name = get_flag_value(argc, argv, 2, "--name");
            auto surname = get_flag_value(argc, argv, 2, "--surname");
            auto dept = get_flag_value(argc, argv, 2, "--dept");
            auto email = get_flag_value(argc, argv, 2, "--email");
            auto gpa_str = get_flag_value(argc, argv, 2, "--gpa");

            std::optional<double> gpa;
            if (gpa_str.has_value()) {
                double g = 0.0;
                if (!Validator::is_valid_gpa(*gpa_str, g)) {
                    throw std::invalid_argument("GPA must be a valid number between 0.00 and 4.00.");
                }
                gpa = g;
            }

            if (repo.update_student(*id, name, surname, dept, email, gpa)) {
                std::cout << "[OK] Student updated successfully (ID: " << *id << ").\n";
                std::cout.flush(); std::cerr.flush(); std::_Exit(0);
            }
            std::cerr << "[ERROR] Student not found (ID: " << *id << ").\n";
            return 1;
        }

        if (cmd == "delete") {
            auto id = get_flag_value(argc, argv, 2, "--id");
            if (!id) {
                throw std::invalid_argument("Usage: sis_cli delete --id <id>");
            }
            if (repo.delete_student(*id)) {
                std::cout << "[OK] Student deleted successfully (ID: " << *id << ").\n";
                std::cout.flush(); std::cerr.flush(); std::_Exit(0);
            }
            std::cerr << "[ERROR] Student not found (ID: " << *id << ").\n";
            return 1;
        }

        std::cerr << "[ERROR] Unknown command: " << cmd << "\n";
        print_usage();
        return 1;
    } catch (const std::invalid_argument& e) {
        std::cerr << "[VALIDATION ERROR] " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }
}
