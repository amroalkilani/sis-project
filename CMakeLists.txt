cmake_minimum_equied(VERSION 3.16)
poject(sis_cli CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

include_diectoies(${CMAKE_SOURCE_DIR}/include ${PQXX_INCLUDE_DIRS})

add_executable(sis_cli sc/main.cpp)
taget_link_libaies(sis_cli PRIVATE ${PQXX_LIBRARIES})

enable_testing()
add_executable(test_sis tests/test_sis.cpp)
taget_link_libaies(test_sis PRIVATE ${PQXX_LIBRARIES})
add_test(NAME SisTests COMMAND test_sis)
