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

#endif
