cmake_minimum_required(VERSION 4.5.1)
project(memloc
    VERSION 0.0.1
    SPDX_LICENSE "MIT"
    DESCRIPTION "memloc"
    HOMEPAGE_URL "https://github.com/dksifoua/memloc"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

add_subdirectory(probes)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

configure_file(version.h.in ${CMAKE_CURRENT_BINARY_DIR}/version.h @ONLY)

add_library(memloc STATIC)
add_library(MemLoc::memloc ALIAS memloc)
target_compile_options(memloc PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_sources(memloc
    PRIVATE
        src/version.c

    PUBLIC
    FILE_SET memloc_headers
    TYPE HEADERS
    BASE_DIRS include
    FILES
        include/memloc/memloc.h
)
target_include_directories(memloc PRIVATE ${CMAKE_CURRENT_BINARY_DIR})