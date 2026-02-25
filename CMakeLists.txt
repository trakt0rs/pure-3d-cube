cmake_minimum_required(VERSION 3.25)
project(Pure3DCube VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(vendor/SDL3-3.4.2)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(cube ${SOURCES})

target_include_directories(cube PRIVATE 
    src
    vendor/SDL3-3.4.2/include
)
target_link_libraries(cube SDL3::SDL3)