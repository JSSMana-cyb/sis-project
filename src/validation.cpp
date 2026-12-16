// validation.cpp - input validation rules (see validation.hpp).
#include "validation.hpp"

#include <regex>

#include "errors.hpp"

namespace sis {

namespace {

bool is_ascii_letter(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool is_digit(unsigned char c) { return c >= '0' && c <= '9'; }

// Bytes >= 0x80 belong to multi-byte UTF-8 characters such as ç, ğ, ı, ö, ş, ü
bool is_utf8_byte(unsigned char c) { return c >= 0x80; }

void check_length(const std::string& field, const std::string& value,
                  std::size_t min, std::size_t max) {
    if (value.size() < min || value.size() > max) {
        throw ValidationError(field + " must be " + std::to_string(min) + "-" +
                              std::to_string(max) + " characters long");
    }
}

void check_no_outer_spaces(const std::string& field, const std::string& value) {
    if (value.front() == ' ' || value.back() == ' ') {
        throw ValidationError(field + " must not start or end with a space");
    }
}

}  // namespace

int parse_id(const std::string& text) {
    if (text.empty() || text.size() > 9) {
        throw ValidationError("id must be a number with 1-9 digits");
    }
    for (unsigned char c : text) {
        if (!is_digit(c)) {
            throw ValidationError("id must contain only digits (got '" + text + "')");
        }
    }
    const int id = std::stoi(text);
    if (id <= 0) {
        throw ValidationError("id must be greater than 0");
    }
    return id;
}

void validate_name(const std::string& field, const std::string& value) {
    check_length(field, value, 1, 50);
    check_no_outer_spaces(field, value);
    bool has_letter = false;
    for (unsigned char c : value) {
        if (is_ascii_letter(c) || is_utf8_byte(c)) {
            has_letter = true;
        } else if (c != ' ' && c != '-' && c != '\'') {
            throw ValidationError(field + " may contain only letters, spaces, - and '");
        }
    }
    if (!has_letter) {
        throw ValidationError(field + " must contain at least one letter");
    }
}

void validate_department(const std::string& value) {
    check_length("department", value, 2, 50);
    check_no_outer_spaces("department", value);
    for (unsigned char c : value) {
        if (!is_ascii_letter(c) && !is_digit(c) && !is_utf8_byte(c) &&
            c != ' ' && c != '-' && c != '&') {
            throw ValidationError(
                "department may contain only letters, digits, spaces, - and &");
        }
    }
}

void validate_email(const std::string& value) {
    check_length("email", value, 6, 100);
    static const std::regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}$)");
    if (!std::regex_match(value, pattern)) {
        throw ValidationError("email '" + value + "' is not a valid address");
    }
}

void validate_student(const Student& student) {
    if (student.id <= 0) {
        throw ValidationError("id must be greater than 0");
    }
    validate_name("name", student.name);
    validate_name("surname", student.surname);
    validate_department(student.department);
    validate_email(student.email);
}

}  // namespace sis
