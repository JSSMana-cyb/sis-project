// database.cpp - PostgreSQL access with libpqxx (see database.hpp).
#include "database.hpp"

#include <cstdlib>

#include "errors.hpp"

namespace sis {

namespace {

std::string required_env(const char* name) {
    const char* value = std::getenv(name);
    if (value == nullptr || *value == '\0') {
        throw ConfigError(std::string("environment variable ") + name + " is not set");
    }
    return value;
}

// Quotes a value for a libpqxx/libpq connection string: 'it\'s'
std::string quote(const std::string& value) {
    std::string out = "'";
    for (char c : value) {
        if (c == '\'' || c == '\\') {
            out += '\\';
        }
        out += c;
    }
    return out + "'";
}

Student row_to_student(const pqxx::row& row) {
    Student s;
    s.id = row["id"].as<int>();
    s.name = row["name"].as<std::string>();
    s.surname = row["surname"].as<std::string>();
    s.department = row["department"].as<std::string>();
    s.email = row["email"].as<std::string>();
    return s;
}

// Turns a unique-constraint error into a message the user understands
ConflictError conflict_from(const pqxx::unique_violation& e, int id, const std::string& email) {
    const std::string text = e.what();
    if (text.find("students_email_key") != std::string::npos) {
        return ConflictError("email " + email + " is already used by another student");
    }
    return ConflictError("a student with id " + std::to_string(id) + " already exists");
}

}  // namespace

std::string connection_string_from_env() {
    const char* port = std::getenv("DB_PORT");
    return "host=" + quote(required_env("DB_HOST")) +
           " port=" + quote(port != nullptr && *port != '\0' ? port : "5432") +
           " dbname=" + quote(required_env("DB_NAME")) +
           " user=" + quote(required_env("DB_USER")) +
           " password=" + quote(required_env("DB_PASSWORD")) +
           " connect_timeout=5";
}

StudentRepository::StudentRepository(const std::string& connection_string)
    : connection_(connection_string) {}

void StudentRepository::ensure_schema() {
    pqxx::work tx(connection_);
    tx.exec(R"(
        CREATE TABLE IF NOT EXISTS students (
            id          INTEGER      NOT NULL CHECK (id > 0),
            name        VARCHAR(50)  NOT NULL,
            surname     VARCHAR(50)  NOT NULL,
            department  VARCHAR(50)  NOT NULL,
            email       VARCHAR(100) NOT NULL,
            created_at  TIMESTAMPTZ  NOT NULL DEFAULT now(),
            CONSTRAINT students_pkey PRIMARY KEY (id),
            CONSTRAINT students_email_key UNIQUE (email)
        ))");
    tx.commit();
}

void StudentRepository::add(const Student& student) {
    try {
        pqxx::work tx(connection_);
        tx.exec_params(
            "INSERT INTO students (id, name, surname, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            student.id, student.name, student.surname, student.department, student.email);
        tx.commit();
    } catch (const pqxx::unique_violation& e) {
        // tx was destroyed without commit, so PostgreSQL already rolled it back
        throw conflict_from(e, student.id, student.email);
    }
}

std::vector<Student> StudentRepository::list() {
    pqxx::work tx(connection_);
    const pqxx::result rows =
        tx.exec("SELECT id, name, surname, department, email FROM students ORDER BY id");
    tx.commit();

    std::vector<Student> students;
    students.reserve(rows.size());
    for (const pqxx::row& row : rows) {
        students.push_back(row_to_student(row));
    }
    return students;
}

std::optional<Student> StudentRepository::find(int id) {
    pqxx::work tx(connection_);
    const pqxx::result rows = tx.exec_params(
        "SELECT id, name, surname, department, email FROM students WHERE id = $1", id);
    tx.commit();
    if (rows.empty()) {
        return std::nullopt;
    }
    return row_to_student(rows[0]);
}

Student StudentRepository::update(int id, const StudentUpdate& changes) {
    Student student;
    try {
        pqxx::work tx(connection_);
        // FOR UPDATE locks the row until commit, so nobody can change it in between
        const pqxx::result rows = tx.exec_params(
            "SELECT id, name, surname, department, email FROM students "
            "WHERE id = $1 FOR UPDATE",
            id);
        if (rows.empty()) {
            throw NotFoundError("no student with id " + std::to_string(id));
        }
        student = row_to_student(rows[0]);
        if (changes.name) student.name = *changes.name;
        if (changes.surname) student.surname = *changes.surname;
        if (changes.department) student.department = *changes.department;
        if (changes.email) student.email = *changes.email;

        tx.exec_params(
            "UPDATE students SET name = $2, surname = $3, department = $4, email = $5 "
            "WHERE id = $1",
            student.id, student.name, student.surname, student.department, student.email);
        tx.commit();
    } catch (const pqxx::unique_violation& e) {
        throw conflict_from(e, id, changes.email.value_or(""));
    }
    return student;
}

void StudentRepository::remove(int id) {
    pqxx::work tx(connection_);
    const pqxx::result result = tx.exec_params("DELETE FROM students WHERE id = $1", id);
    if (result.affected_rows() == 0) {
        throw NotFoundError("no student with id " + std::to_string(id));
    }
    tx.commit();
}

}  // namespace sis
