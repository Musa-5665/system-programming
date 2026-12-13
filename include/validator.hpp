#ifndef VALIDATOR_HPP
#define VALIDATOR_HPP

#include <string>

// Each function returns an empty string if the value is fine,
// otherwise it returns an error message.

std::string validate_id(const std::string& id);
std::string validate_name(const std::string& field, const std::string& value);
std::string validate_dept(const std::string& dept);
std::string validate_email(const std::string& email);

#endif
