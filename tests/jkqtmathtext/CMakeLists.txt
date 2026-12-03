cmake_minimum_required(VERSION 3.23)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)

file(GLOB mathtext_tests CONFIGURE_DEPENDS "test_mathtext_*.cpp")
foreach(source IN LISTS mathtext_tests)
    get_filename_component(test_name "${source}" NAME_WE)
    jkqtplotter_add_jkqtmathtext_test(${test_name})
    set_tests_properties(${test_name} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endforeach()
