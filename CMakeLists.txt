cmake_minimum_required(VERSION 3.20)
project(bad_apple)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

add_executable(bad_apple src/main.cpp)

target_link_libraries(bad_apple ${OpenCV_LIBS})
