// main.cpp - Student Information System command line entry point.
#include <iostream>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "cli.hpp"
#include "database.hpp"
#include "errors.hpp"
#include "logger.hpp"

namespace {

// Pads text to a column width. Counts characters, not bytes, so that
// Turkish letters (2 bytes in UTF-8) do not break the table layout.
std::string pad(const std::string& text, std::size_t width) {
    std::size_t chars = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) {  // skip UTF-8 continuation bytes
            ++chars;
        }
    }
    return chars >= width ? text + ' ' : text + std::string(width - chars, ' ');
}

void print_students(const std::vector<sis::Student>& students) {
    std::cout << pad("ID", 10) << pad("NAME", 16) << pad("SURNAME", 16) << pad("DEPT", 14)
              << "EMAIL" << '\n';
    for (const sis::Student& s : students) {
        std::cout << pad(std::to_string(s.id), 10) << pad(s.name, 16) << pad(s.surname, 16)
                  << pad(s.department, 14) << s.email << '\n';
    }
    std::cout << students.size() << " student(s)\n";
}

std::string describe(const sis::Student& s) {
    return "id=" + std::to_string(s.id) + " name=" + s.name + " surname=" + s.surname +
           " dept=" + s.department + " email=" + s.email;
}

int run(const sis::Command& command, const sis::Logger& logger) {
    sis::StudentRepository repo(sis::connection_string_from_env());
    repo.ensure_schema();

    switch (command.type) {
        case sis::CommandType::Add: {
            const sis::Student student = sis::student_from(command);
            repo.add(student);
            std::cout << "Student " << student.id << " added.\n";
            logger.info("add " + describe(student));
            break;
        }
        case sis::CommandType::List: {
            const std::vector<sis::Student> students = repo.list();
            print_students(students);
            logger.info("list count=" + std::to_string(students.size()));
            break;
        }
        case sis::CommandType::Update: {
            const int id = sis::id_from(command);
            const sis::Student student = repo.update(id, sis::update_from(command));
            std::cout << "Student " << id << " updated.\n";
            print_students({student});
            logger.info("update " + describe(student));
            break;
        }
        case sis::CommandType::Delete: {
            const int id = sis::id_from(command);
            repo.remove(id);
            std::cout << "Student " << id << " deleted.\n";
            logger.info("delete id=" + std::to_string(id));
            break;
        }
        case sis::CommandType::Help:
            std::cout << sis::usage_text();
            break;
    }
    return 0;
}

int fail(const sis::Logger& logger, std::string message, int exit_code) {
    // libpq messages end with a newline, remove it so the output stays tidy
    while (!message.empty() && (message.back() == '\n' || message.back() == ' ')) {
        message.pop_back();
    }
    std::cerr << "Error: " << message << '\n';
    logger.error(message);
    return exit_code;
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    const sis::Logger logger(sis::Logger::path_from_env());

    try {
        const sis::Command command = sis::parse_command(args);
        if (command.type == sis::CommandType::Help) {
            std::cout << sis::usage_text();
            return 0;
        }
        return run(command, logger);
    } catch (const sis::ValidationError& e) {
        return fail(logger, e.what(), 1);
    } catch (const sis::NotFoundError& e) {
        return fail(logger, e.what(), 2);
    } catch (const sis::ConflictError& e) {
        return fail(logger, e.what(), 2);
    } catch (const sis::ConfigError& e) {
        return fail(logger, e.what(), 3);
    } catch (const pqxx::broken_connection& e) {
        return fail(logger, std::string("cannot connect to the database: ") + e.what(), 3);
    } catch (const pqxx::sql_error& e) {
        return fail(logger, std::string("database error: ") + e.what(), 3);
    } catch (const std::exception& e) {
        return fail(logger, std::string("unexpected error: ") + e.what(), 4);
    }
}
