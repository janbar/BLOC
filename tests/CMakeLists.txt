
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

###############################################################################
# add definitions
if (MSVC)
  add_definitions ("/D_CRT_SECURE_NO_WARNINGS")
  set (CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} /W3")
  set (CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} /W3")
  set (CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /W3 /Od /RTC1 /EHsc /nologo")
  set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /W3 /Od /RTC1 /EHsc /nologo")
endif ()

###############################################################################
# configure
include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}
)

###############################################################################
# add unit tests
include(UnitTestProject)

add_library(runner STATIC runner.cpp)

unittest_project(NAME test_parse_constant SOURCES test_parse_constant.cpp TARGET runner blocc)
unittest_project(NAME test_operators_integer SOURCES test_operators_integer.cpp TARGET runner blocc)
unittest_project(NAME test_operators_numeric SOURCES test_operators_numeric.cpp TARGET runner blocc)
unittest_project(NAME test_operators_type_mixing SOURCES test_operators_type_mixing.cpp TARGET runner blocc)
unittest_project(NAME test_operators_boolean SOURCES test_operators_boolean.cpp TARGET runner blocc)
unittest_project(NAME test_operators_relational SOURCES test_operators_relational.cpp TARGET runner blocc)
unittest_project(NAME test_math_constant SOURCES test_math_constant.cpp TARGET runner blocc)
unittest_project(NAME test_tuple SOURCES test_tuple.cpp TARGET runner blocc)
unittest_project(NAME test_table SOURCES test_table.cpp TARGET runner blocc)
unittest_project(NAME test_math_builtin SOURCES test_math_builtin.cpp TARGET runner blocc)
unittest_project(NAME test_statement_loop SOURCES test_statement_loop.cpp TARGET runner blocc)
unittest_project(NAME perf_hash SOURCES perf_hash.cpp TARGET runner blocc)
unittest_project(NAME perf_prim SOURCES perf_prim.cpp TARGET runner blocc)
unittest_project(NAME test_exception_handling SOURCES test_exception_handling.cpp TARGET runner blocc)
unittest_project(NAME test_function SOURCES test_function.cpp TARGET runner blocc)
unittest_project(NAME test_member_expression SOURCES test_member_expression.cpp TARGET runner blocc)
unittest_project(NAME test_clone SOURCES test_clone.cpp TARGET runner blocc)
unittest_project(NAME test_function_nocopy SOURCES test_function_nocopy.cpp TARGET runner blocc)
unittest_project(NAME test_invalidate_symbol SOURCES test_invalidate_symbol.cpp TARGET runner blocc)

add_executable(test_c_api test_c_api.c)
add_dependencies(test_c_api blocc)
target_link_libraries(test_c_api blocc)

add_executable(binary64_perf binary64_perf.cpp)
add_dependencies(test_c_api blocc)
target_link_libraries(binary64_perf blocc)
