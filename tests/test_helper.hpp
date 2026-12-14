#ifndef TEST_HELPER_HPP
#define TEST_HELPER_HPP

#include <iostream>
#include <string>

// Very small test helper: no framework, just a pass and fail counter
static int passed_count = 0;
static int failed_count = 0;

// Prints [PASS] or [FAIL] for one test and counts it
void check(bool condition, const std::string& test_name) {
    if (condition) {
        std::cout << "[PASS] " << test_name << std::endl;
        passed_count++;
    } else {
        std::cout << "[FAIL] " << test_name << std::endl;
        failed_count++;
    }
}

// Prints the summary, returns 0 if all tests passed, otherwise 1
int finish() {
    std::cout << passed_count << " passed, " << failed_count << " failed" << std::endl;
    if (failed_count == 0) {
        return 0;
    }
    return 1;
}

#endif
