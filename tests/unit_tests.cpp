// unit_tests.cpp - tests for validation and command line parsing.
// These tests do not need a database.
#include "cli.hpp"
#include "errors.hpp"
#include "test_framework.hpp"
#include "validation.hpp"

using sis::ValidationError;

// ---------- validation ----------

TEST(parse_id_accepts_positive_numbers) {
    CHECK(sis::parse_id("1001") == 1001);
    CHECK(sis::parse_id("1") == 1);
}

TEST(parse_id_rejects_bad_values) {
    CHECK_THROWS(sis::parse_id(""), ValidationError);
    CHECK_THROWS(sis::parse_id("0"), ValidationError);
    CHECK_THROWS(sis::parse_id("-5"), ValidationError);
    CHECK_THROWS(sis::parse_id("12a"), ValidationError);
    CHECK_THROWS(sis::parse_id("1234567890"), ValidationError);  // too many digits
}

TEST(names_accept_turkish_letters_and_hyphens) {
    sis::validate_name("name", "Ali");
    sis::validate_name("name", "Çağrı");
    sis::validate_name("surname", "Yılmaz-Öztürk");
    sis::validate_name("surname", "O'Neil");
}

TEST(names_reject_digits_symbols_and_bad_length) {
    CHECK_THROWS(sis::validate_name("name", ""), ValidationError);
    CHECK_THROWS(sis::validate_name("name", "Ali3"), ValidationError);
    CHECK_THROWS(sis::validate_name("name", "Ali;DROP"), ValidationError);
    CHECK_THROWS(sis::validate_name("name", " Ali"), ValidationError);
    CHECK_THROWS(sis::validate_name("name", std::string(51, 'a')), ValidationError);
}

TEST(department_rules) {
    sis::validate_department("CSE");
    sis::validate_department("Computer Engineering");
    CHECK_THROWS(sis::validate_department("C"), ValidationError);
    CHECK_THROWS(sis::validate_department("CSE!"), ValidationError);
}

TEST(email_rules) {
    sis::validate_email("ali@school.edu");
    sis::validate_email("ali.yilmaz+test@stu.fbu.edu.tr");
    CHECK_THROWS(sis::validate_email("ali.school.edu"), ValidationError);
    CHECK_THROWS(sis::validate_email("ali@school"), ValidationError);
    CHECK_THROWS(sis::validate_email("ali @school.edu"), ValidationError);
}

// ---------- command line parsing ----------

TEST(parse_add_command) {
    const sis::Command cmd = sis::parse_command({"add", "--id", "1001", "--name", "Ali",
                                                 "--surname", "Yilmaz", "--dept", "CSE",
                                                 "--email", "ali@school.edu"});
    CHECK(cmd.type == sis::CommandType::Add);
    const sis::Student s = sis::student_from(cmd);
    CHECK(s.id == 1001);
    CHECK(s.name == "Ali");
    CHECK(s.email == "ali@school.edu");
}

TEST(add_requires_all_fields) {
    CHECK_THROWS(sis::parse_command({"add", "--id", "1001", "--name", "Ali"}), ValidationError);
}

TEST(unknown_command_and_option_are_rejected) {
    CHECK_THROWS(sis::parse_command({}), ValidationError);
    CHECK_THROWS(sis::parse_command({"remove", "--id", "1"}), ValidationError);
    CHECK_THROWS(sis::parse_command({"delete", "--id", "1", "--name", "Ali"}), ValidationError);
    CHECK_THROWS(sis::parse_command({"list", "extra"}), ValidationError);
}

TEST(option_without_value_is_rejected) {
    CHECK_THROWS(sis::parse_command({"delete", "--id"}), ValidationError);
    CHECK_THROWS(sis::parse_command({"update", "--id", "--name", "Ali"}), ValidationError);
}

TEST(update_needs_at_least_one_field) {
    CHECK_THROWS(sis::parse_command({"update", "--id", "1001"}), ValidationError);
    const sis::Command cmd =
        sis::parse_command({"update", "--id", "1001", "--email", "new@school.edu"});
    const sis::StudentUpdate u = sis::update_from(cmd);
    CHECK(u.email && *u.email == "new@school.edu");
    CHECK(!u.name && !u.surname && !u.department);
}

TEST(invalid_values_are_caught_when_building_objects) {
    const sis::Command bad_email = sis::parse_command(
        {"add", "--id", "7", "--name", "Ali", "--surname", "Yilmaz", "--dept", "CSE",
         "--email", "not-an-email"});
    CHECK_THROWS(sis::student_from(bad_email), ValidationError);
    const sis::Command bad_id = sis::parse_command({"delete", "--id", "abc"});
    CHECK_THROWS(sis::id_from(bad_id), ValidationError);
}

TEST(help_command) {
    CHECK(sis::parse_command({"help"}).type == sis::CommandType::Help);
    CHECK(sis::parse_command({"--help"}).type == sis::CommandType::Help);
    CHECK(sis::usage_text().find("Usage: sis") != std::string::npos);
}

int main() { return test::run_all_tests(); }
