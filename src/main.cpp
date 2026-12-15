#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "database.hpp"
#include "logger.hpp"
#include "student.hpp"
#include "student_repository.hpp"
#include "validator.hpp"

void print_usage() {
    std::cout << "SIS - Student Information System\n"
              << "\n"
              << "Usage:\n"
              << "  sis add --id N --name X --surname X --dept X --email X\n"
              << "  sis list\n"
              << "  sis update --id N [--name X] [--surname X] [--dept X] [--email X]\n"
              << "  sis delete --id N\n"
              << "  sis help\n"
              << "\n"
              << "Examples:\n"
              << "  sis update --id 1001 --email ali.yilmaz@school.edu\n"
              << "  sis delete --id 1001\n";
}

// Reads "--key value" pairs starting at argv[2] into the options map.
// Returns an error message, or an empty string if everything is fine.
std::string parse_options(int argc, char* argv[], std::map<std::string, std::string>& options) {
    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];
        if (key != "--id" && key != "--name" && key != "--surname" &&
            key != "--dept" && key != "--email") {
            return "unknown option: " + key;
        }
        if (i + 1 >= argc) {
            return "missing value for option " + key;
        }
        options[key] = argv[i + 1];
    }
    return "";
}

int run_add(int argc, char* argv[]) {
    std::map<std::string, std::string> options;
    std::string error = parse_options(argc, argv, options);
    if (!error.empty()) {
        Logger::error(error);
        std::cerr << "Error: " << error << "\n\n";
        print_usage();
        return 1;
    }

    // All options are required
    bool missing = false;
    for (std::string key : {"--id", "--name", "--surname", "--dept", "--email"}) {
        if (options.count(key) == 0) {
            Logger::error("missing option " + key);
            std::cerr << "Error: missing option " << key << "\n";
            missing = true;
        }
    }
    if (missing) {
        std::cerr << "\n";
        print_usage();
        return 1;
    }

    // Check every field and print every problem
    std::vector<std::string> problems;
    problems.push_back(validate_id(options["--id"]));
    problems.push_back(validate_name("name", options["--name"]));
    problems.push_back(validate_name("surname", options["--surname"]));
    problems.push_back(validate_dept(options["--dept"]));
    problems.push_back(validate_email(options["--email"]));

    bool invalid = false;
    for (const std::string& problem : problems) {
        if (!problem.empty()) {
            Logger::error("Invalid input: " + problem);
            std::cerr << "Error: " << problem << "\n";
            invalid = true;
        }
    }
    if (invalid) {
        return 1;
    }

    Student student;
    student.id = std::stoi(options["--id"]);
    student.name = options["--name"];
    student.surname = options["--surname"];
    student.department = options["--dept"];
    student.email = options["--email"];

    pqxx::connection conn(build_connection_string());
    create_table(conn);

    error = add_student(conn, student);
    if (!error.empty()) {
        std::cerr << "Error: " << error << "\n";
        return 1;
    }
    std::cout << "Student " << student.id << " added successfully.\n";
    return 0;
}

int run_update(int argc, char* argv[]) {
    std::map<std::string, std::string> options;
    std::string error = parse_options(argc, argv, options);
    if (!error.empty()) {
        Logger::error(error);
        std::cerr << "Error: " << error << "\n\n";
        print_usage();
        return 1;
    }

    // --id is required
    if (options.count("--id") == 0) {
        Logger::error("missing option --id");
        std::cerr << "Error: missing option --id\n\n";
        print_usage();
        return 1;
    }

    // At least one field to change is required
    if (options.size() < 2) {
        error = "nothing to update, give at least one of --name, --surname, --dept, --email";
        Logger::error(error);
        std::cerr << "Error: " << error << "\n\n";
        print_usage();
        return 1;
    }

    // Check the id and every given field, print every problem
    std::vector<std::string> problems;
    problems.push_back(validate_id(options["--id"]));
    if (options.count("--name") > 0) {
        problems.push_back(validate_name("name", options["--name"]));
    }
    if (options.count("--surname") > 0) {
        problems.push_back(validate_name("surname", options["--surname"]));
    }
    if (options.count("--dept") > 0) {
        problems.push_back(validate_dept(options["--dept"]));
    }
    if (options.count("--email") > 0) {
        problems.push_back(validate_email(options["--email"]));
    }

    bool invalid = false;
    for (const std::string& problem : problems) {
        if (!problem.empty()) {
            Logger::error("Invalid input: " + problem);
            std::cerr << "Error: " << problem << "\n";
            invalid = true;
        }
    }
    if (invalid) {
        return 1;
    }

    // Empty string means "not given" (given values are never empty here)
    Student changes;
    changes.id = std::stoi(options["--id"]);
    changes.name = options["--name"];
    changes.surname = options["--surname"];
    changes.department = options["--dept"];
    changes.email = options["--email"];

    pqxx::connection conn(build_connection_string());
    create_table(conn);

    error = update_student(conn, changes);
    if (!error.empty()) {
        std::cerr << "Error: " << error << "\n";
        return 1;
    }
    std::cout << "Student " << changes.id << " updated successfully.\n";
    return 0;
}

int run_delete(int argc, char* argv[]) {
    std::map<std::string, std::string> options;
    std::string error = parse_options(argc, argv, options);

    // Only --id is allowed and it is required
    if (error.empty() && (options.count("--id") == 0 || options.size() != 1)) {
        error = "delete needs exactly one option: --id N";
    }
    if (!error.empty()) {
        Logger::error(error);
        std::cerr << "Error: " << error << "\n\n";
        print_usage();
        return 1;
    }

    error = validate_id(options["--id"]);
    if (!error.empty()) {
        Logger::error("Invalid input: " + error);
        std::cerr << "Error: " << error << "\n\n";
        print_usage();
        return 1;
    }

    int id = std::stoi(options["--id"]);

    pqxx::connection conn(build_connection_string());
    create_table(conn);

    error = delete_student(conn, id);
    if (!error.empty()) {
        std::cerr << "Error: " << error << "\n";
        return 1;
    }
    std::cout << "Student " << id << " deleted successfully.\n";
    return 0;
}

int run_list(int argc) {
    if (argc > 2) {
        Logger::error("list does not take options");
        std::cerr << "Error: list does not take options\n\n";
        print_usage();
        return 1;
    }

    pqxx::connection conn(build_connection_string());
    create_table(conn);

    std::vector<Student> students = list_students(conn);
    if (students.empty()) {
        std::cout << "No students found.\n";
        return 0;
    }

    std::cout << std::left
              << std::setw(10) << "ID"
              << std::setw(20) << "NAME"
              << std::setw(20) << "SURNAME"
              << std::setw(20) << "DEPARTMENT"
              << "EMAIL" << "\n";
    for (const Student& s : students) {
        std::cout << std::left
                  << std::setw(10) << s.id
                  << std::setw(20) << s.name
                  << std::setw(20) << s.surname
                  << std::setw(20) << s.department
                  << s.email << "\n";
    }
    return 0;
}

int main(int argc, char* argv[]) {
    try {
        // No arguments or "help": show usage and exit with 0
        if (argc < 2 || std::string(argv[1]) == "help") {
            print_usage();
            return 0;
        }

        std::string command = argv[1];

        // Log the whole command line (it never contains the password)
        std::string line = "Command:";
        for (int i = 1; i < argc; i++) {
            line += " ";
            line += argv[i];
        }
        Logger::info(line);

        if (command == "add") {
            return run_add(argc, argv);
        }
        if (command == "list") {
            return run_list(argc);
        }
        if (command == "update") {
            return run_update(argc, argv);
        }
        if (command == "delete") {
            return run_delete(argc, argv);
        }

        Logger::error("unknown command: " + command);
        std::cerr << "Error: unknown command: " << command << "\n\n";
        print_usage();
        return 1;
    } catch (const std::exception& e) {
        Logger::error(std::string("Unexpected error: ") + e.what());
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    } catch (...) {
        Logger::error("Unknown error");
        std::cerr << "Error: unknown error\n";
        return 1;
    }
}
