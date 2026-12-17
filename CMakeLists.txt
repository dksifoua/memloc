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

add_library(memloc_warnings INTERFACE)
add_library(MemLoc::warnings ALIAS memloc_warnings)
target_compile_options(memloc_warnings INTERFACE -Wall -Wextra -Werror -Wpedantic -Wconversion -Wshadow)

add_library(memloc_internal INTERFACE)
add_library(MemLoc::internal ALIAS memloc_internal)
target_sources(memloc_internal
    INTERFACE
        FILE_SET memloc_internal_headers
        TYPE HEADERS
        BASE_DIRS src
        FILES
            src/internal/alignment.h
            src/internal/checked.h
)

add_library(memloc STATIC)
add_library(MemLoc::memloc ALIAS memloc)
target_include_directories(memloc PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(memloc PRIVATE MemLoc::internal MemLoc::warnings)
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