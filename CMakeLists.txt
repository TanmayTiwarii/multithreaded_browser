cmake_minimum_required(VERSION 3.10)
project(browser)

add_executable(browser src/main.cpp)

# Gumbo include + libs
include_directories(${CMAKE_SOURCE_DIR}/include)
link_directories(${CMAKE_SOURCE_DIR}/libs)

# Explicitly give the import library path
target_link_libraries(browser ws2_32 ${CMAKE_SOURCE_DIR}/libs/libgumbo.dll.a)
