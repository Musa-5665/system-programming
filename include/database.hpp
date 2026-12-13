#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <string>

#include <pqxx/pqxx>

// Builds the connection string from the POSTGRES_* environment variables.
// Throws std::runtime_error if a variable is missing.
std::string build_connection_string();

// Creates the students table if it does not exist yet
void create_table(pqxx::connection& conn);

#endif
