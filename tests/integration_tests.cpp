// Integration tests for add, list, update and delete (needs PostgreSQL)
// Only runs on a database whose name ends with _test.
#include <cstdlib>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "database.hpp"
#include "student.hpp"
#include "student_repository.hpp"
#include "test_helper.hpp"

// Removes all rows so every test starts with an empty table
void clear_table(pqxx::connection& conn) {
    pqxx::work txn(conn);
    txn.exec("DELETE FROM students");
    txn.commit();
}

// Small helper to build a student in one line
Student make_student(int id, const std::string& name, const std::string& surname,
                     const std::string& dept, const std::string& email) {
    Student s;
    s.id = id;
    s.name = name;
    s.surname = surname;
    s.department = dept;
    s.email = email;
    return s;
}

int main() {
    // Safety check: never run on the real database
    const char* db = std::getenv("POSTGRES_DB");
    std::string db_name = (db == nullptr) ? "" : db;
    std::string suffix = "_test";
    if (db_name.size() < suffix.size() ||
        db_name.substr(db_name.size() - suffix.size()) != suffix) {
        std::cout << "refusing to run: POSTGRES_DB must end with _test" << std::endl;
        return 1;
    }

    std::cout << "Running integration tests on " << db_name << std::endl;

    pqxx::connection conn(build_connection_string());
    create_table(conn);

    // 1. Add a student, then list returns it with the same values
    clear_table(conn);
    std::string error = add_student(conn, make_student(1, "Ali", "Yilmaz", "CSE", "ali@school.edu"));
    std::vector<Student> students = list_students(conn);
    check(error == "" && students.size() == 1 &&
          students[0].id == 1 &&
          students[0].name == "Ali" &&
          students[0].surname == "Yilmaz" &&
          students[0].department == "CSE" &&
          students[0].email == "ali@school.edu",
          "add student and list returns it");

    // 2. Duplicate id gives an error and the table does not change (rollback)
    clear_table(conn);
    add_student(conn, make_student(1, "Ali", "Yilmaz", "CSE", "ali@school.edu"));
    add_student(conn, make_student(2, "Ayse", "Demir", "EEE", "ayse@school.edu"));
    error = add_student(conn, make_student(1, "Other", "Person", "ME", "other@school.edu"));
    students = list_students(conn);
    check(error != "" && students.size() == 2,
          "duplicate id is rejected and nothing is added");

    // 3. Update changes only the given fields
    clear_table(conn);
    add_student(conn, make_student(1, "Ali", "Yilmaz", "CSE", "ali@school.edu"));
    Student changes = make_student(1, "", "", "EEE", "");  // only change the department
    error = update_student(conn, changes);
    students = list_students(conn);
    check(error == "" && students.size() == 1 &&
          students[0].name == "Ali" &&
          students[0].surname == "Yilmaz" &&
          students[0].department == "EEE" &&
          students[0].email == "ali@school.edu",
          "update changes only the given fields");

    // 4. Update with an email that another student has gives an error (rollback)
    clear_table(conn);
    add_student(conn, make_student(1, "Ali", "Yilmaz", "CSE", "ali@school.edu"));
    add_student(conn, make_student(2, "Ayse", "Demir", "EEE", "ayse@school.edu"));
    changes = make_student(2, "Zeynep", "", "", "ali@school.edu");
    error = update_student(conn, changes);
    students = list_students(conn);
    check(error != "" && students.size() == 2 &&
          students[1].id == 2 &&
          students[1].name == "Ayse" &&
          students[1].email == "ayse@school.edu",
          "update with duplicate email is rejected and student is unchanged");

    // 5. Delete removes the student, deleting again gives "Student not found"
    clear_table(conn);
    add_student(conn, make_student(1, "Ali", "Yilmaz", "CSE", "ali@school.edu"));
    std::string first_delete = delete_student(conn, 1);
    students = list_students(conn);
    std::string second_delete = delete_student(conn, 1);
    check(first_delete == "" && students.size() == 0 &&
          second_delete == "Student not found",
          "delete removes the student, second delete gives not found");

    clear_table(conn);
    return finish();
}
