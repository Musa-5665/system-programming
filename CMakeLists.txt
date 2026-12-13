cmake_minimum_required(VERSION 3.16)
project(sis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

# All code except main.cpp goes into a library (tests can link it later)
add_library(sis_core STATIC
    src/logger.cpp
    src/validator.cpp
    src/database.cpp
    src/student_repository.cpp
)
target_include_directories(sis_core PUBLIC include ${PQXX_INCLUDE_DIRS})
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARIES})

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
