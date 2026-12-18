add_library(engine STATIC src/engine.cpp)
target_include_directories(engine PUBLIC include)

add_library(cell STATIC src/cell.cpp)
target_include_directories(cell PUBLIC include)

add_library(board STATIC src/board.cpp)
target_include_directories(board PUBLIC include)
target_link_libraries(board PUBLIC cell)