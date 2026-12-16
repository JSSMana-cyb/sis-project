// integration_tests.cpp - tests against a real PostgreSQL database.
// They use the same DB_HOST, DB_PORT, DB_NAME, DB_USER, DB_PASSWORD variables
// as the application. Without DB_HOST the tests are skipped (exit code 77).
#include <cstdlib>
#include <iostream>

#include <pqxx/pqxx>

#include "database.hpp"
#include "errors.hpp"
#include "test_framework.hpp"

namespace {

// Test ids are far away from real data and are removed before each test
constexpr int kId1 = 900000001;
constexpr int kId2 = 900000002;

sis::StudentRepository make_repo() {
    sis::StudentRepository repo(sis::connection_string_from_env());
    repo.ensure_schema();
    pqxx::connection conn(sis::connection_string_from_env());
    pqxx::work tx(conn);
    tx.exec_params("DELETE FROM students WHERE id IN ($1, $2)", kId1, kId2);
    tx.commit();
    return repo;
}

sis::Student sample(int id, const std::string& email) {
    return sis::Student{id, "Ali", "Yilmaz", "CSE", email};
}

}  // namespace

TEST(add_and_find_student) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId1, "it1@sis-test.example"));
    const auto found = repo.find(kId1);
    CHECK(found.has_value());
    CHECK(found->name == "Ali");
    CHECK(found->email == "it1@sis-test.example");
}

TEST(list_contains_added_students_in_id_order) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId2, "it2@sis-test.example"));
    repo.add(sample(kId1, "it1@sis-test.example"));
    int position1 = -1;
    int position2 = -1;
    const auto students = repo.list();
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == kId1) position1 = static_cast<int>(i);
        if (students[i].id == kId2) position2 = static_cast<int>(i);
    }
    CHECK(position1 >= 0 && position2 >= 0);
    CHECK(position1 < position2);
}

TEST(duplicate_id_is_rejected_and_rolled_back) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId1, "it1@sis-test.example"));
    CHECK_THROWS(repo.add(sample(kId1, "other@sis-test.example")), sis::ConflictError);
    // The failed insert must not have changed the existing row
    CHECK(repo.find(kId1)->email == "it1@sis-test.example");
}

TEST(duplicate_email_is_rejected) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId1, "same@sis-test.example"));
    CHECK_THROWS(repo.add(sample(kId2, "same@sis-test.example")), sis::ConflictError);
    CHECK(!repo.find(kId2).has_value());
}

TEST(update_changes_only_given_fields) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId1, "it1@sis-test.example"));
    sis::StudentUpdate changes;
    changes.email = "it1-new@sis-test.example";
    const sis::Student updated = repo.update(kId1, changes);
    CHECK(updated.email == "it1-new@sis-test.example");
    CHECK(repo.find(kId1)->email == "it1-new@sis-test.example");
    CHECK(repo.find(kId1)->name == "Ali");
}

TEST(update_to_existing_email_is_rolled_back) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId1, "it1@sis-test.example"));
    repo.add(sample(kId2, "it2@sis-test.example"));
    sis::StudentUpdate changes;
    changes.name = "Veli";
    changes.email = "it1@sis-test.example";
    CHECK_THROWS(repo.update(kId2, changes), sis::ConflictError);
    // Neither the name nor the email of student 2 changed
    CHECK(repo.find(kId2)->name == "Ali");
    CHECK(repo.find(kId2)->email == "it2@sis-test.example");
}

TEST(update_and_delete_missing_student_throw_not_found) {
    sis::StudentRepository repo = make_repo();
    sis::StudentUpdate changes;
    changes.name = "Veli";
    CHECK_THROWS(repo.update(kId1, changes), sis::NotFoundError);
    CHECK_THROWS(repo.remove(kId1), sis::NotFoundError);
}

TEST(delete_removes_student) {
    sis::StudentRepository repo = make_repo();
    repo.add(sample(kId1, "it1@sis-test.example"));
    repo.remove(kId1);
    CHECK(!repo.find(kId1).has_value());
}

int main() {
    const char* host = std::getenv("DB_HOST");
    if (host == nullptr || *host == '\0') {
        std::cout << "DB_HOST is not set, skipping integration tests\n";
        return 77;
    }
    const int result = test::run_all_tests();
    try {
        make_repo();  // clean up the test rows
    } catch (const std::exception& e) {
        std::cerr << "cleanup failed: " << e.what() << '\n';
        return 1;
    }
    return result;
}
