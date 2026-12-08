cmake_minimum_required(VERSION 3.15)
project(AstarVisualizer CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(astar Main.cpp Node.cpp)
target_include_directories(astar PRIVATE Libraries/include)
# The bundled SDL2 is 64-bit Windows only.
target_link_libraries(astar PRIVATE "${CMAKE_SOURCE_DIR}/Libraries/lib/SDL2d.lib")

if(MSVC)
    target_compile_options(astar PRIVATE /W3)
else()
    target_compile_options(astar PRIVATE -Wall -Wextra)
    # Lets the program run without MinGW on the PATH.
    target_link_options(astar PRIVATE -static)
endif()

add_custom_command(TARGET astar POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/SDL2d.dll" "$<TARGET_FILE_DIR:astar>")
