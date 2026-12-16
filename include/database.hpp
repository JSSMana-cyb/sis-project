// database.hpp - PostgreSQL access with libpqxx.
// Every public method runs inside its own transaction: it is committed when
// the method succeeds and rolled back automatically when an exception is thrown.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

namespace sis {

// Builds a libpqxx connection string from DB_HOST, DB_PORT, DB_NAME,
// DB_USER and DB_PASSWORD. Throws ConfigError when one is missing.
std::string connection_string_from_env();

class StudentRepository {
public:
    explicit StudentRepository(const std::string& connection_string);

    // Creates the students table if it does not exist yet
    void ensure_schema();

    void add(const Student& student);                // ConflictError on duplicate id/email
    std::vector<Student> list();                     // ordered by id
    std::optional<Student> find(int id);
    Student update(int id, const StudentUpdate& changes);  // NotFoundError, ConflictError
    void remove(int id);                             // NotFoundError

private:
    pqxx::connection connection_;
};

}  // namespace sis
