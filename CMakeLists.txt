## Cosmic root CMakeLists.txt
## SPDX-License-Identifier: zlib

cmake_minimum_required(VERSION 3.30)
project(Cosmic
    VERSION 0.1.0
    LANGUAGES C CXX
)

## ----------------------------------------------------------------------------
## General Project Pre-Setup
## ----------------------------------------------------------------------------

message(STATUS "Building Cosmic in ${CMAKE_BUILD_TYPE} mode")

## ----------------------------------------------------------------------------
## Ensuring some stdlib stuff exists
## ----------------------------------------------------------------------------

include(CheckIncludeFile)

include(CheckIncludeFile)

set(COSMIC_REQUIRED_C_HEADERS
    stdint.h
    stdlib.h
    stdio.h
    stddef.h
    stdarg.h
    string.h
)

foreach(HEADER IN LISTS COSMIC_REQUIRED_C_HEADERS)
    string(MAKE_C_IDENTIFIER "${HEADER}" HEADER_ID)
    string(TOUPPER "${HEADER_ID}" HEADER_ID)

    check_include_file("${HEADER}" "COSMIC_HAS_${HEADER_ID}")

    if(NOT COSMIC_HAS_${HEADER_ID})
        message(FATAL_ERROR
            "Required C header '${HEADER}' is missing. "
            "Please verify your compiler installation."
        )
    endif()
endforeach()

message(STATUS "C includes found!")

include(CheckIncludeFileCXX)

set(COSMIC_REQUIRED_CXX_HEADERS
    algorithm
    array
    atomic
    chrono
    cstddef
    cstdint
    filesystem
    functional
    iostream
    memory
    mutex
    optional
    string
    string_view
    thread
    unordered_map
    utility
    variant
    vector
)

foreach(HEADER IN LISTS COSMIC_REQUIRED_CXX_HEADERS)
    string(MAKE_C_IDENTIFIER "${HEADER}" HEADER_ID)
    string(TOUPPER "${HEADER_ID}" HEADER_ID)

    check_include_file_cxx("${HEADER}" "COSMIC_HAS_CXX_${HEADER_ID}")

    if(NOT COSMIC_HAS_CXX_${HEADER_ID})
        message(FATAL_ERROR
            "Required C++ header '${HEADER}' is missing. "
            "Please verify your compiler and standard library."
        )
    endif()
endforeach()

message(STATUS "C++ includes found!")

## ----------------------------------------------------------------------------
## Dependency Collection
## ----------------------------------------------------------------------------

include(FetchContent)

FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.26
    SYSTEM
    EXCLUDE_FROM_ALL
)

FetchContent_Declare(
    joltphysics
    GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
    GIT_TAG v5.7.0
    SYSTEM
    EXCLUDE_FROM_ALL
)   

FetchContent_Declare(
    sdl
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.22
    SYSTEM
    EXCLUDE_FROM_ALL
)

## ----------------------------------------------------------------------------
## Source and Header Collection
## ----------------------------------------------------------------------------