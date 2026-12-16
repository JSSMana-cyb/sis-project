// errors.hpp - exception types used by the Student Information System.
// Each type maps to its own exit code in main.cpp.
#pragma once

#include <stdexcept>

namespace sis {

// Invalid command line input (exit code 1)
struct ValidationError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// The requested student does not exist (exit code 2)
struct NotFoundError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// The id or email is already used by another student (exit code 2)
struct ConflictError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// Missing or wrong configuration, e.g. DB_HOST not set (exit code 3)
struct ConfigError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

}  // namespace sis
