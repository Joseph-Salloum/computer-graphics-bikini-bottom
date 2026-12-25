
cmake_minimum_required(VERSION 3.24)

project(BikiniBottom
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# GLFW configuration
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

# Place executable inside the build directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(cmake/Dependencies.cmake)

# Find platform OpenGL and GLU libraries
find_package(OpenGL REQUIRED)

# Collect source files
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(BikiniBottom ${PROJECT_SOURCES})

# Project headers
target_include_directories(BikiniBottom
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Link dependencies
target_link_libraries(BikiniBottom PRIVATE
    glfw
    OpenGL::GL
    OpenGL::GLU
)

# Copy assets beside the executable
add_custom_command(TARGET BikiniBottom POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:BikiniBottom>/assets"
)

# Compiler warnings
if(MSVC)
    target_compile_options(BikiniBottom PRIVATE /W4)
else()
    target_compile_options(BikiniBottom PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
