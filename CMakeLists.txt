cmake_minimum_required(VERSION 3.21)

project(TicTacToe VERSION 1.0.0 DESCRIPTION "A modular terminal tic-tac-toe game" LANGUAGES CXX)

include(CTest)
include(GNUInstallDirs)
include(cmake/ProjectOptions.cmake)

add_library(tictactoe_core STATIC src/board.cpp src/game.cpp src/ai.cpp)
add_library(TicTacToe::Core ALIAS tictactoe_core)
target_compile_features(tictactoe_core PUBLIC cxx_std_20)
target_include_directories(tictactoe_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
tictactoe_project_options(tictactoe_core)

add_library(tictactoe_console STATIC src/console.cpp)
add_library(TicTacToe::Console ALIAS tictactoe_console)
target_link_libraries(tictactoe_console PUBLIC TicTacToe::Core)
tictactoe_project_options(tictactoe_console)

add_executable(tictactoe app/main.cpp)
configure_file(cmake/version.hpp.in generated/tictactoe/version.hpp @ONLY)
target_include_directories(tictactoe PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_link_libraries(tictactoe PRIVATE TicTacToe::Console)
tictactoe_project_options(tictactoe)

if(BUILD_TESTING)
    add_executable(tictactoe_tests tests/tests.cpp)
    target_link_libraries(tictactoe_tests PRIVATE TicTacToe::Console)
    tictactoe_project_options(tictactoe_tests)
    add_test(NAME tictactoe.tests COMMAND tictactoe_tests)
    set_tests_properties(tictactoe.tests PROPERTIES TIMEOUT 60)
    add_test(NAME tictactoe.help COMMAND tictactoe --help)
    set_tests_properties(tictactoe.help PROPERTIES PASS_REGULAR_EXPRESSION "--mode")
    add_test(NAME tictactoe.version
        COMMAND ${CMAKE_COMMAND}
            "-DEXECUTABLE=$<TARGET_FILE:tictactoe>"
            "-DEXPECTED_VERSION=${PROJECT_VERSION}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_version.cmake")
    add_test(NAME tictactoe.invalid_arguments COMMAND tictactoe --mode invalid)
    set_tests_properties(tictactoe.invalid_arguments PROPERTIES WILL_FAIL TRUE)
endif()

install(TARGETS tictactoe RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
