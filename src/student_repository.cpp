#include "student_repository.hpp"

#include "logger.hpp"

// If commit() is not reached, the pqxx::work object is destroyed
// and the transaction is rolled back automatically.

std::string add_student(pqxx::connection& conn, const Student& student) {
    try {
        pqxx::work txn(conn);
        txn.exec_params(
            "INSERT INTO students (id, name, surname, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            student.id, student.name, student.surname, student.department, student.email);
        txn.commit();
        Logger::info("Added student " + std::to_string(student.id));
        return "";
    } catch (const pqxx::unique_violation& e) {
        Logger::error("Add failed, duplicate id or email: " + std::string(e.what()));
        return "A student with this id or email already exists";
    } catch (const pqxx::sql_error& e) {
        Logger::error("Add failed, SQL error: " + std::string(e.what()));
        return "Database error while adding the student";
    } catch (const std::exception& e) {
        Logger::error("Add failed: " + std::string(e.what()));
        return "Could not add the student";
    }
}

std::vector<Student> list_students(pqxx::connection& conn) {
    std::vector<Student> students;
    try {
        pqxx::work txn(conn);
        pqxx::result rows = txn.exec(
            "SELECT id, name, surname, department, email FROM students ORDER BY id");
        txn.commit();

        for (const auto& row : rows) {
            Student s;
            s.id = row[0].as<int>();
            s.name = row[1].c_str();
            s.surname = row[2].c_str();
            s.department = row[3].c_str();
            s.email = row[4].c_str();
            students.push_back(s);
        }
    } catch (const std::exception& e) {
        Logger::error("List failed: " + std::string(e.what()));
        throw;
    }
    Logger::info("Listed " + std::to_string(students.size()) + " students");
    return students;
}

std::string update_student(pqxx::connection& conn, const Student& changes) {
    try {
        pqxx::work txn(conn);

        // 1. Read the current row
        pqxx::result rows = txn.exec_params(
            "SELECT id, name, surname, department, email FROM students WHERE id = $1",
            changes.id);
        if (rows.empty()) {
            Logger::error("Update failed, student " + std::to_string(changes.id) + " not found");
            return "Student not found";
        }

        Student student;
        student.id = changes.id;
        student.name = rows[0][1].c_str();
        student.surname = rows[0][2].c_str();
        student.department = rows[0][3].c_str();
        student.email = rows[0][4].c_str();

        // 2. Replace only the fields that were given
        if (!changes.name.empty()) {
            student.name = changes.name;
        }
        if (!changes.surname.empty()) {
            student.surname = changes.surname;
        }
        if (!changes.department.empty()) {
            student.department = changes.department;
        }
        if (!changes.email.empty()) {
            student.email = changes.email;
        }

        // 3. Write the row back
        txn.exec_params(
            "UPDATE students SET name = $2, surname = $3, department = $4, email = $5 "
            "WHERE id = $1",
            student.id, student.name, student.surname, student.department, student.email);
        txn.commit();
        Logger::info("Updated student " + std::to_string(student.id));
        return "";
    } catch (const pqxx::unique_violation& e) {
        Logger::error("Update failed, duplicate email: " + std::string(e.what()));
        return "A student with this email already exists";
    } catch (const pqxx::sql_error& e) {
        Logger::error("Update failed, SQL error: " + std::string(e.what()));
        return "Database error while updating the student";
    } catch (const std::exception& e) {
        Logger::error("Update failed: " + std::string(e.what()));
        return "Could not update the student";
    }
}

std::string delete_student(pqxx::connection& conn, int id) {
    try {
        pqxx::work txn(conn);
        pqxx::result result = txn.exec_params("DELETE FROM students WHERE id = $1", id);
        if (result.affected_rows() == 0) {
            // Nothing was deleted, so there is nothing to commit
            Logger::error("Delete failed, student " + std::to_string(id) + " not found");
            return "Student not found";
        }
        txn.commit();
        Logger::info("Deleted student " + std::to_string(id));
        return "";
    } catch (const pqxx::sql_error& e) {
        Logger::error("Delete failed, SQL error: " + std::string(e.what()));
        return "Database error while deleting the student";
    } catch (const std::exception& e) {
        Logger::error("Delete failed: " + std::string(e.what()));
        return "Could not delete the student";
    }
}
