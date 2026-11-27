cmake_minimum_required(VERSION 3.5)
project(coursework_screenshot LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test Sql)

add_library(annotation_lib src/annotation.hpp src/annotation.cpp)
target_link_libraries(annotation_lib PRIVATE Qt6::Core Qt6::Gui)

add_executable(screenshot_app 
    src/main.cpp 
    src/annotation.hpp src/annotation.cpp 
    src/canvas_widget.hpp src/canvas_widget.cpp 
    src/main_window.hpp src/main_window.cpp 
    src/database.hpp src/database.cpp
    src/save_thread.hpp src/save_thread.cpp
)
target_link_libraries(screenshot_app PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql annotation_lib)

enable_testing()
add_executable(test_annotation tests/test_annotation.cpp)
target_link_libraries(test_annotation PRIVATE Qt6::Core Qt6::Gui Qt6::Test annotation_lib)
add_test(NAME AnnotationTest COMMAND test_annotation)
set_tests_properties(AnnotationTest PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
