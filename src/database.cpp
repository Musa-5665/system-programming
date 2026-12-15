#include "database.hpp"

#include <cstdlib>
#include <stdexcept>

#include "logger.hpp"

// Reads one environment variable, throws if it is missing or empty
static std::string get_env(const std::string& name) {
    const char* value = std::getenv(name.c_str());
    if (value == nullptr || std::string(value).empty()) {
        throw std::runtime_error("missing environment variable " + name + " (check your .env file)");
    }
    return value;
}

std::string build_connection_string() {
    std::string host = get_env("POSTGRES_HOST");
    std::string port = get_env("POSTGRES_PORT");
    std::string db = get_env("POSTGRES_DB");
    std::string user = get_env("POSTGRES_USER");
    std::string password = get_env("POSTGRES_PASSWORD");

    // Only log the safe values, never the password
    Logger::info("Connecting to database " + db + " at " + host + ":" + port + " as " + user);

    return "host=" + host + " port=" + port + " dbname=" + db +
           " user=" + user + " password=" + password;
}

void create_table(pqxx::connection& conn) {
    pqxx::work txn(conn);
    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY, "
        "name VARCHAR(50) NOT NULL, "
        "surname VARCHAR(50) NOT NULL, "
        "department VARCHAR(50) NOT NULL, "
        "email VARCHAR(100) NOT NULL UNIQUE)");
    txn.commit();
}
