cmake_minimum_required(VERSION 3.16)
project(Complexity)

set(CMAKE_CXX_STANDARD 20)

add_compile_options(-Wall -Wextra -Wconversion -Wsign-conversion -pedantic)

# Headers
add_library(complexity_common INTERFACE)
target_include_directories(complexity_common INTERFACE ${CMAKE_SOURCE_DIR})

# 4 executables (1 by mode)
add_executable(main_check ${CMAKE_SOURCE_DIR}/main_check.cpp)
target_link_libraries(main_check PRIVATE complexity_common)

add_executable(main_count ${CMAKE_SOURCE_DIR}/main_count.cpp)
target_link_libraries(main_count PRIVATE complexity_common)

add_executable(main_time ${CMAKE_SOURCE_DIR}/main_time.cpp)
target_link_libraries(main_time PRIVATE complexity_common)

add_executable(main_csv ${CMAKE_SOURCE_DIR}/main_csv.cpp)
target_link_libraries(main_csv PRIVATE complexity_common)
