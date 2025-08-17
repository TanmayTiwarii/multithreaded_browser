cmake_minimum_required(VERSION 3.10)
project(browser)

add_executable(browser src/main.cpp)

target_link_libraries(browser ws2_32)
