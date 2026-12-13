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
