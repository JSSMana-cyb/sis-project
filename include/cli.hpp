// cli.hpp - command line parsing.
// Turns arguments like  add --id 1001 --name Ali ...  into a Command.
#pragma once

#include <map>
#include <string>
#include <vector>

#include "student.hpp"

namespace sis {

enum class CommandType { Add, List, Update, Delete, Help };

struct Command {
    CommandType type = CommandType::Help;
    std::map<std::string, std::string> options;  // "--id 1001" -> {"id", "1001"}
};

// Parses the arguments after the program name. Throws ValidationError.
Command parse_command(const std::vector<std::string>& args);

// Builds and validates objects from the parsed options. Throw ValidationError.
int id_from(const Command& command);
Student student_from(const Command& command);       // for add
StudentUpdate update_from(const Command& command);  // for update

// Text printed by "sis help"
std::string usage_text();

}  // namespace sis
