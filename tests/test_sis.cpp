#include "logger.hpp"
#include "student_db.hpp"
#include "validator.hpp"

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int tests_passed = 0;

void pass_test(const std::string& name) {
    ++tests_passed;
    std::cout << "[PASS] " << name << "\n";
}

void run_unit_tests() {
    // 1. Valid and invalid IDs
    assert(Validator::is_valid_id("1001"));
    assert(Validator::is_valid_id("STU-2026_01"));
    assert(!Validator::is_valid_id(""));
    assert(!Validator::is_valid_id("bad id with spaces"));
    pass_test("Unit: Student ID validation");

    // 2. Name & surname validation
    assert(Validator::is_valid_name_part("Ali"));
    assert(Validator::is_valid_name_part("O'Connor"));
    assert(!Validator::is_valid_name_part(""));
    assert(!Validator::is_valid_name_part("Ali123"));
    pass_test("Unit: Name and surname validation");

    // 3. Email validation
    assert(Validator::is_valid_email("ali.yilmaz@stu.fbu.edu.tr"));
    assert(!Validator::is_valid_email("invalid-email"));
    assert(!Validator::is_valid_email("@domain.com"));
    assert(!Validator::is_valid_email("user@domain"));
    pass_test("Unit: Email validation");

    // 4. GPA validation
    double gpa = 0.0;
    assert(Validator::is_valid_gpa("3.75", gpa) && gpa == 3.75);
    assert(Validator::is_valid_gpa("0.00", gpa) && gpa == 0.0);
    assert(Validator::is_valid_gpa("4.00", gpa) && gpa == 4.0);
    assert(!Validator::is_valid_gpa("4.50", gpa));
    assert(!Validator::is_valid_gpa("-0.1", gpa));
    assert(!Validator::is_valid_gpa("abc", gpa));
    pass_test("Unit: GPA range and numeric validation");

    // 5. Trim helper
    assert(Validator::trim("  CSE  ") == "CSE");
    assert(Validator::trim("   ").empty());
    pass_test("Unit: Whitespace trim helper");
}

void run_integration_tests() {
    const char* run_db = std::getenv("RUN_DB_TESTS");
    if (!run_db || std::string(run_db) != "1") {
        std::cout << "[SKIP] Integration DB tests skipped (set RUN_DB_TESTS=1 to run against PostgreSQL).\n";
        return;
    }

    Logger logger("/tmp/sis_test.log");
    StudentRepository repo(build_conn_str_from_env(), logger);
    repo.ensure_schema();

    const std::string test_id = "TEST_9901";
    try { repo.delete_student(test_id); } catch (...) {}

    // 6. Add student
    Student s{test_id, "Zeynep", "Demir", "Software Engineering", "zeynep.test@stu.fbu.edu.tr", 3.85};
    assert(repo.add_student(s));
    pass_test("Integration: Add student (transaction commit)");

    // 7. Duplicate ID should fail and roll back cleanly
    bool dup_threw = false;
    try {
        repo.add_student(s);
    } catch (const std::exception&) {
        dup_threw = true;
    }
    assert(dup_threw);
    pass_test("Integration: Duplicate student ID triggers rollback/error");

    // 8. List students includes added record
    auto all = repo.list_students();
    bool found = false;
    for (const auto& item : all) {
        if (item.id == test_id && item.name == "Zeynep" && item.department == "Software Engineering") {
            found = true;
            break;
        }
    }
    assert(found);
    pass_test("Integration: List students retrieves inserted row");

    // 9. Update student
    assert(repo.update_student(test_id, std::nullopt, std::nullopt, std::string("AI Engineering"),
                               std::string("zeynep.ai@stu.fbu.edu.tr"), 3.92));
    auto updated_list = repo.list_students();
    bool updated_ok = false;
    for (const auto& item : updated_list) {
        if (item.id == test_id && item.department == "AI Engineering" && item.email == "zeynep.ai@stu.fbu.edu.tr") {
            updated_ok = true;
            break;
        }
    }
    assert(updated_ok);
    pass_test("Integration: Update student persists changes");

    // 10. Delete student
    assert(repo.delete_student(test_id));
    assert(!repo.delete_student(test_id));
    pass_test("Integration: Delete student removes row and handles missing ID");
}

}  // namespace

int main() {
    run_unit_tests();
    run_integration_tests();
    std::cout << "\nAll executed tests passed (" << tests_passed << " assertions).\n";
    std::cout.flush();
    std::cerr.flush();
    std::_Exit(0);
}
