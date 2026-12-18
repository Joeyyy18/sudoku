add_executable(tests test_board.cpp)

target_link_libraries(tests PRIVATE board)

add_test(NAME board_tests COMMAND tests)