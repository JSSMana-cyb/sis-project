// validation.hpp - input validation rules. All functions throw
// sis::ValidationError with a readable message when the input is wrong.
#pragma once

#include <string>

#include "student.hpp"

namespace sis {

// "1001" -> 1001. Only digits, 1 to 9 digits, greater than 0.
int parse_id(const std::string& text);

// Name or surname: 1-50 characters, letters (Turkish letters too), space, - and '
void validate_name(const std::string& field, const std::string& value);

// Department: 2-50 characters, letters, digits, space, - and &
void validate_department(const std::string& value);

// Email: simple user@domain.tld check, at most 100 characters
void validate_email(const std::string& value);

// Runs all checks above on a complete student
void validate_student(const Student& student);

}  // namespace sis
