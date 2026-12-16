// cli.cpp - command line parsing (see cli.hpp).
#include "cli.hpp"

#include <set>

#include "errors.hpp"
#include "validation.hpp"

namespace sis {

namespace {

struct CommandRule {
    CommandType type;
    std::set<std::string> allowed;   // options this command accepts
    std::set<std::string> required;  // options that must be given
};

CommandRule rule_for(const std::string& name) {
    if (name == "add") {
        return {CommandType::Add,
                {"id", "name", "surname", "dept", "email"},
                {"id", "name", "surname", "dept", "email"}};
    }
    if (name == "list") {
        return {CommandType::List, {}, {}};
    }
    if (name == "update") {
        return {CommandType::Update, {"id", "name", "surname", "dept", "email"}, {"id"}};
    }
    if (name == "delete") {
        return {CommandType::Delete, {"id"}, {"id"}};
    }
    if (name == "help" || name == "--help" || name == "-h") {
        return {CommandType::Help, {}, {}};
    }
    throw ValidationError("unknown command '" + name + "' (try: sis help)");
}

bool is_option(const std::string& arg) { return arg.size() > 2 && arg.rfind("--", 0) == 0; }

}  // namespace

Command parse_command(const std::vector<std::string>& args) {
    if (args.empty()) {
        throw ValidationError("missing command (try: sis help)");
    }

    const CommandRule rule = rule_for(args[0]);
    Command command;
    command.type = rule.type;

    for (std::size_t i = 1; i < args.size(); i += 2) {
        const std::string& arg = args[i];
        if (!is_option(arg)) {
            throw ValidationError("unexpected argument '" + arg + "'");
        }
        const std::string key = arg.substr(2);
        if (rule.allowed.count(key) == 0) {
            throw ValidationError("option --" + key + " is not valid for '" + args[0] + "'");
        }
        if (i + 1 >= args.size() || is_option(args[i + 1])) {
            throw ValidationError("option --" + key + " needs a value");
        }
        if (command.options.count(key) != 0) {
            throw ValidationError("option --" + key + " is given more than once");
        }
        command.options[key] = args[i + 1];
    }

    for (const std::string& key : rule.required) {
        if (command.options.count(key) == 0) {
            throw ValidationError("missing required option --" + key);
        }
    }
    if (command.type == CommandType::Update && command.options.size() < 2) {
        throw ValidationError("update needs at least one of --name, --surname, --dept, --email");
    }
    return command;
}

int id_from(const Command& command) { return parse_id(command.options.at("id")); }

Student student_from(const Command& command) {
    Student student;
    student.id = id_from(command);
    student.name = command.options.at("name");
    student.surname = command.options.at("surname");
    student.department = command.options.at("dept");
    student.email = command.options.at("email");
    validate_student(student);
    return student;
}

StudentUpdate update_from(const Command& command) {
    StudentUpdate update;
    const auto& opts = command.options;
    if (opts.count("name") != 0) {
        validate_name("name", opts.at("name"));
        update.name = opts.at("name");
    }
    if (opts.count("surname") != 0) {
        validate_name("surname", opts.at("surname"));
        update.surname = opts.at("surname");
    }
    if (opts.count("dept") != 0) {
        validate_department(opts.at("dept"));
        update.department = opts.at("dept");
    }
    if (opts.count("email") != 0) {
        validate_email(opts.at("email"));
        update.email = opts.at("email");
    }
    return update;
}

std::string usage_text() {
    return "Usage: sis <command> [options]\n"
           "\n"
           "Commands:\n"
           "  add      --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
           "  list\n"
           "  update   --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
           "  delete   --id <id>\n"
           "  help     Show this message\n"
           "\n"
           "Exit codes: 0 ok, 1 invalid input, 2 not found or duplicate, 3 database error\n";
}

}  // namespace sis
