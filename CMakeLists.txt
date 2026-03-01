cmake_minimum_required(VERSION 3.20)
project(bad_apple)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

find_library(FFMPEG_AVUTIL avutil)
find_library(FFMPEG_AVCODEC avcodec)
find_library(FFMPEG_AVFORMAT avformat)
find_library(FFMPEG_SWSCALE swscale)

include_directories(/usr/include)

add_executable(bad_apple src/main.cpp)

target_link_libraries(bad_apple ${OpenCV_LIBS} ${FFMPEG_AVUTIL} ${FFMPEG_AVCODEC} ${FFMPEG_AVFORMAT} ${FFMPEG_SWSCALE})
