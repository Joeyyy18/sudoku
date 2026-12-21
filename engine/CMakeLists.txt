add_library(cell STATIC src/cell.cpp)
target_include_directories(cell PUBLIC include)

add_library(board STATIC src/board.cpp)
target_include_directories(board PUBLIC include)
target_link_libraries(board PUBLIC cell)

add_library(window STATIC src/window.cpp)
target_include_directories(window PUBLIC include)
target_link_libraries(window PUBLIC board raylib)