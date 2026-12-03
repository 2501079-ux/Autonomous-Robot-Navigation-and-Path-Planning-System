cmake_minimum_required(VERSION 3.16)
project(AutonomousRobotNavigation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(autonav_core
    modules/src/AvlTree.cpp
    modules/src/BinarySearchTree.cpp
    modules/src/GridGraph.cpp
    modules/src/IntHashTable.cpp
    modules/src/Queue.cpp
    src/NavigationModel.cpp
)
target_include_directories(autonav_core PUBLIC modules/include src)

enable_testing()
function(add_project_test target source)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE autonav_core)
    add_test(NAME ${target} COMMAND ${target})
endfunction()

add_project_test(test_queue modules/tests/test_queue.cpp)
add_project_test(test_hash_table modules/tests/test_hash_table.cpp)
add_project_test(test_binary_search_tree modules/tests/test_binary_search_tree.cpp)
add_project_test(test_avl_tree modules/tests/test_avl_tree.cpp)
add_project_test(test_grid_graph modules/tests/test_grid_graph.cpp)
add_project_test(test_navigation_model modules/tests/test_navigation_model.cpp)

find_package(SFML 2.5 COMPONENTS graphics window system QUIET)
if(SFML_FOUND)
    add_executable(robot_navigation src/main.cpp src/NavigationApp.cpp)
    target_link_libraries(robot_navigation PRIVATE autonav_core
        sfml-graphics sfml-window sfml-system)
else()
    message(WARNING "SFML 2.5+ was not found. The standalone data-structure tests can still be built.")
endif()
