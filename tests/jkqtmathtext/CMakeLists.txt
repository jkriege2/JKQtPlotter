cmake_minimum_required(VERSION 3.23)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)

jkqtplotter_add_jkqtmathtext_test(test_mathtext_logical_operators)
set_tests_properties(test_mathtext_logical_operators PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
