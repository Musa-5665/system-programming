#include "validator.hpp"

// id must be a positive integer (digits only)
std::string validate_id(const std::string& id) {
    if (id.empty()) {
        return "id must not be empty";
    }
    for (char c : id) {
        if (c < '0' || c > '9') {
            return "id must be a positive integer";
        }
    }
    // max 9 digits so it fits into an int
    if (id.size() > 9) {
        return "id is too large";
    }
    if (std::stoi(id) <= 0) {
        return "id must be a positive integer";
    }
    return "";
}

// Used for name and surname: not empty, max 50 characters
std::string validate_name(const std::string& field, const std::string& value) {
    if (value.empty()) {
        return field + " must not be empty";
    }
    if (value.size() > 50) {
        return field + " must be at most 50 characters";
    }
    return "";
}

// Department: not empty, max 50 characters
std::string validate_dept(const std::string& dept) {
    if (dept.empty()) {
        return "dept must not be empty";
    }
    if (dept.size() > 50) {
        return "dept must be at most 50 characters";
    }
    return "";
}

// Email: no spaces, one '@' with text before it, a '.' after the '@'
std::string validate_email(const std::string& email) {
    if (email.empty()) {
        return "email must not be empty";
    }
    if (email.size() > 100) {
        return "email must be at most 100 characters";
    }
    if (email.find(' ') != std::string::npos) {
        return "email must not contain spaces";
    }

    std::size_t at = email.find('@');
    if (at == std::string::npos || email.find('@', at + 1) != std::string::npos) {
        return "email must contain exactly one '@'";
    }
    if (at == 0) {
        return "email must have text before the '@'";
    }
    if (email.find('.', at + 1) == std::string::npos) {
        return "email must have a '.' after the '@'";
    }
    return "";
}
