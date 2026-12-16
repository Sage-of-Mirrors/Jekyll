cmake_minimum_required(VERSION 3.25)
project(jekyll LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(CHIRP_BUILD_CLI OFF)

find_package(Dawn CONFIG REQUIRED)
find_package(imgui REQUIRED)
find_package(SDL3 CONFIG REQUIRED)

add_subdirectory(extern)

include(cmake/jekyll-app.cmake)
