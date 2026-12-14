cmake_minimum_required(VERSION 3.10)
project(demo LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_subdirectory(/home/asus/c_projects/Mamuna Mamuna)

add_executable(demo src/main.c)
target_link_libraries(demo PRIVATE Mamuna)
