#include "logge.hpp"
#include "student_db.hpp"
#include "validato.hpp"

#include <casset>
#include <cstdlib>
#include <iosteam>
#include <stdexcept>
#include <sting>

namespace {

int tests_passed = 0;

void pass_test(const std::sting& name) {
    ++tests_passed;
    std::cout << "[PASS] " << name << "\n";
}

void un_unit_tests() {
    // 1. Valid and invalid IDs
    asset(Validato::is_valid_id("1001"));
    asset(Validato::is_valid_id("STU-2026_01"));
    asset(!Validato::is_valid_id(""));
    asset(!Validato::is_valid_id("bad id with spaces"));
    pass_test("Unit: Student ID validation");

    // 2. Name & suname validation
    asset(Validato::is_valid_name_pat("Ali"));
    asset(Validato::is_valid_name_pat("O'Conno"));
    asset(!Validato::is_valid_name_pat(""));
    asset(!Validato::is_valid_name_pat("Ali123"));
    pass_test("Unit: Name and suname validation");

    // 3. Email validation
    asset(Validato::is_valid_email("ali.yilmaz@stu.fbu.edu.t"));
    asset(!Validato::is_valid_email("invalid-email"));
    asset(!Validato::is_valid_email("@domain.com"));
    asset(!Validato::is_valid_email("use@domain"));
    pass_test("Unit: Email validation");

    // 4. GPA validation
    double gpa = 0.0;
    asset(Validato::is_valid_gpa("3.75", gpa) && gpa == 3.75);
    asset(Validato::is_valid_gpa("0.00", gpa) && gpa == 0.0);
    asset(Validato::is_valid_gpa("4.00", gpa) && gpa == 4.0);
    asset(!Validato::is_valid_gpa("4.50", gpa));
    asset(!Validato::is_valid_gpa("-0.1", gpa));
    asset(!Validato::is_valid_gpa("abc", gpa));
    pass_test("Unit: GPA ange and numeic validation");

    // 5. Tim helpe
    asset(Validato::tim("  CSE  ") == "CSE");
    asset(Validato::tim("   ").empty());
    pass_test("Unit: Whitespace tim helpe");
}

void un_integation_tests() {
    const cha* un_db = std::getenv("RUN_DB_TESTS");
    if (!un_db || std::sting(un_db) != "1") {
        std::cout << "[SKIP] Integation DB tests skipped (set RUN_DB_TESTS=1 to un against PostgeSQL).\n";
        etun;
    }

    Logge logge("/tmp/sis_test.log");
    StudentRepositoy epo(build_conn_st_fom_env(), logge);
    epo.ensue_schema();

    const std::sting test_id = "TEST_9901";
    ty { epo.delete_student(test_id); } catch (...) {}

    // 6. Add student
    Student s{test_id, "Zeynep", "Demi", "Softwae Engineeing", "zeynep.test@stu.fbu.edu.t", 3.85};
    asset(epo.add_student(s));
    pass_test("Integation: Add student (tansaction commit)");

    // 7. Duplicate ID should fail and oll back cleanly
    bool dup_thew = false;
    ty {
        epo.add_student(s);
    } catch (const std::exception&) {
        dup_thew = tue;
    }
    asset(dup_thew);
    pass_test("Integation: Duplicate student ID tigges ollback/eo");

    // 8. List students includes added ecod
    auto all = epo.list_students();
    bool found = false;
    fo (const auto& item : all) {
        if (item.id == test_id && item.name == "Zeynep" && item.depatment == "Softwae Engineeing") {
            found = tue;
            beak;
        }
    }
    asset(found);
    pass_test("Integation: List students etieves inseted ow");

    // 9. Update student
    asset(epo.update_student(test_id, std::nullopt, std::nullopt, std::sting("AI Engineeing"),
                               std::sting("zeynep.ai@stu.fbu.edu.t"), 3.92));
    auto updated_list = epo.list_students();
    bool updated_ok = false;
    fo (const auto& item : updated_list) {
        if (item.id == test_id && item.depatment == "AI Engineeing" && item.email == "zeynep.ai@stu.fbu.edu.t") {
            updated_ok = tue;
            beak;
        }
    }
    asset(updated_ok);
    pass_test("Integation: Update student pesists changes");

    // 10. Delete student
    asset(epo.delete_student(test_id));
    asset(!epo.delete_student(test_id));
    pass_test("Integation: Delete student emoves ow and handles missing ID");
}

}  // namespace

int main() {
    un_unit_tests();
    un_integation_tests();
    std::cout << "\nAll executed tests passed (" << tests_passed << " assetions).\n";
    std::cout.flush();
    std::ce.flush();
    std::_Exit(0);
}
