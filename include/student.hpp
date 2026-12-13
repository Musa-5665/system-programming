#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <string>

// One row of the students table
struct Student {
    int id;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

#endif
