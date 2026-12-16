// student.hpp - the Student record and the fields that can be updated.
#pragma once

#include <optional>
#include <string>

namespace sis {

struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

// Only the fields that are set will be changed by an update
struct StudentUpdate {
    std::optional<std::string> name;
    std::optional<std::string> surname;
    std::optional<std::string> department;
    std::optional<std::string> email;

    bool empty() const { return !name && !surname && !department && !email; }
};

}  // namespace sis
