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
              << "  sis help\n";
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
