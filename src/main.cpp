// Student Information System - command line entry point
#include <iostream>
#include <string>

namespace {

void print_usage() {
    std::cout <<
        "Usage: sis <command> [options]\n"
        "\n"
        "Commands:\n"
        "  add      --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
        "  list\n"
        "  update   --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
        "  delete   --id <id>\n"
        "  help     Show this message\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    const std::string command = argv[1];

    if (command == "help" || command == "--help" || command == "-h") {
        print_usage();
        return 0;
    }

    if (command == "add" || command == "list" ||
        command == "update" || command == "delete") {
        std::cout << "Command '" << command << "' is not implemented yet.\n";
        return 0;
    }

    std::cerr << "Error: unknown command '" << command << "'\n\n";
    print_usage();
    return 1;
}
