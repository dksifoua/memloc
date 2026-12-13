cmake_minimum_required(VERSION 4.4.3)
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

add_subdirectory(probes)