// Unit tests for the input validation (no database needed)
#include <string>

#include "test_helper.hpp"
#include "validator.hpp"

int main() {
    std::cout << "Running unit tests" << std::endl;

    // 1. A normal id is accepted (empty string means no error)
    check(validate_id("1001") == "", "valid id is accepted");

    // 2. Bad ids are rejected
    bool bad_ids_rejected = validate_id("0") != "" &&
                            validate_id("abc") != "" &&
                            validate_id("1234567890") != "";
    check(bad_ids_rejected, "invalid ids are rejected (0, abc, too many digits)");

    // 3. Empty name and too long name (51 characters) are rejected
    std::string long_name(51, 'a');
    bool bad_names_rejected = validate_name("name", "") != "" &&
                              validate_name("name", long_name) != "";
    check(bad_names_rejected, "empty name and too long name are rejected");

    // 4. A normal email is accepted
    check(validate_email("ali.yilmaz@school.edu") == "", "valid email is accepted");

    // 5. Bad emails are rejected
    bool bad_emails_rejected = validate_email("ali.school.edu") != "" &&
                               validate_email("ali@@school.edu") != "" &&
                               validate_email("ali @school.edu") != "" &&
                               validate_email("ali@school") != "";
    check(bad_emails_rejected, "invalid emails are rejected (no @, two @, space, no dot after @)");

    return finish();
}
