#ifndef STUDENT_REPOSITORY_HPP
#define STUDENT_REPOSITORY_HPP

#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

// Inserts one student. Returns an empty string on success,
// otherwise an error message.
std::string add_student(pqxx::connection& conn, const Student& student);

// Returns all students ordered by id. Throws on database errors.
std::vector<Student> list_students(pqxx::connection& conn);

// Updates the student with changes.id. Empty fields in changes are
// not changed. Returns an empty string on success, otherwise an error message.
std::string update_student(pqxx::connection& conn, const Student& changes);

// Deletes the student with this id. Returns an empty string on success,
// otherwise an error message.
std::string delete_student(pqxx::connection& conn, int id);

#endif
