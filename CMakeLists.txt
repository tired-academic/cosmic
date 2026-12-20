## Cosmic root CMakeLists.txt
## SPDX-License-Identifier: zlib

cmake_minimum_required(VERSION 3.30)
project(Cosmic
    VERSION 0.1.0
    LANGUAGES C CXX
)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Building Cosmic in ${CMAKE_BUILD_TYPE} mode")

## ----------------------------------------------------------------------------
## Pre-Setup, checking out user config options
## ----------------------------------------------------------------------------

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS OFF)

option(COSMIC_BUILD_EDITOR "Build the Cosmic editor." OFF)

# Sane defaults are sane for a reason. use -DCOSMIC_GRAPHICS_BACKEND to change these
if(NOT APPLE)
    set(COSMIC_GRAPHICS_BACKEND "SDL" CACHE STRING "What graphical backend you want Cosmic to use.")
else()
    set(COSMIC_GRAPHICS_BACKEND "Metal" CACHE STRING "What graphical backend you want Cosmic to use.")
endif()

set(COSMIC_SUPPORTED_GRAPHICS_BACKENDS
    "SDL"
    "Metal"
    "Vulkan"
)

if(NOT COSMIC_GRAPHICS_BACKEND IN_LIST COSMIC_SUPPORTED_GRAPHICS_BACKENDS)
    message(FATAL_ERROR
        "'${COSMIC_GRAPHICS_BACKEND}' is not a supported graphics backend."
    )
endif()

## ----------------------------------------------------------------------------
## Ensuring some stdlib stuff exists
## ----------------------------------------------------------------------------

include(CheckIncludeFile)

set(COSMIC_REQUIRED_C_HEADERS
    stdint.h
    stdlib.h
    stdio.h
    stddef.h
    stdarg.h
    string.h
    limits.h
    memory.h
    math.h
)

foreach(HEADER IN LISTS COSMIC_REQUIRED_C_HEADERS)
    string(MAKE_C_IDENTIFIER "${HEADER}" HEADER_ID)
    string(TOUPPER "${HEADER_ID}" HEADER_ID)

    check_include_file("${HEADER}" "COSMIC_HAS_${HEADER_ID}")

    if(NOT COSMIC_HAS_${HEADER_ID})
        message(FATAL_ERROR
            "Required C header '${HEADER}' is missing. "
            "Please verify your compiler installation and standard headers."
        )
    endif()
endforeach()

message(STATUS "C includes found!")

include(CheckIncludeFileCXX)

set(COSMIC_REQUIRED_CXX_HEADERS
    cmath
    cstdint
    iostream
    memory
    string
    string_view
    thread
    unordered_map
    utility
    type_traits
)

foreach(HEADER IN LISTS COSMIC_REQUIRED_CXX_HEADERS)
    string(MAKE_C_IDENTIFIER "${HEADER}" HEADER_ID)
    string(TOUPPER "${HEADER_ID}" HEADER_ID)

    check_include_file_cxx("${HEADER}" "COSMIC_HAS_CXX_${HEADER_ID}")

    if(NOT COSMIC_HAS_CXX_${HEADER_ID})
        message(FATAL_ERROR
            "Required C++ header '${HEADER}' is missing. "
            "Please verify your compiler and standard libraries."
        )
    endif()
endforeach()

message(STATUS "C++ includes found!")

## ----------------------------------------------------------------------------
## Dependency Collection (core dependencies that must be present)
## ----------------------------------------------------------------------------

include(FetchContent)

## Miniaudio is small, provides all the bits we need and is public domain
FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.26
    SYSTEM
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(miniaudio)

## Jolt physics is under the MIT license, zlib but wordier
## You may see errors about missing a Vulkan SDK or DXC on macOS,
## this is intended behavior.
FetchContent_Declare(
    joltphysics
    GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
    GIT_TAG v5.7.0
    SOURCE_SUBDIR Build
    SYSTEM
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(joltphysics)

## Spiffy compression, and the source of our license, how compatible
FetchContent_Declare(
    zlib
    GIT_REPOSITORY https://github.com/madler/zlib.git
    GIT_TAG v1.4
    SYSTEM
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(zlib)

## GLM, because re-writing math would hurt my bones
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
    SYSTEM
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(glm)

## cgltf - glTF/GLB model ingestion (MIT)
set(CGLTF_INCLUDE_DIR "${PROJECT_BINARY_DIR}/_deps/cgltf")
set(CGLTF_HEADER "${CGLTF_INCLUDE_DIR}/cgltf.h")

if(NOT EXISTS "${CGLTF_HEADER}")
    message(STATUS "Downloading cgltf...")

    file(MAKE_DIRECTORY "${CGLTF_INCLUDE_DIR}")

    file(DOWNLOAD
        "https://raw.githubusercontent.com/jkuhlmann/cgltf/refs/heads/master/cgltf.h"
        "${CGLTF_HEADER}.tmp"
        TLS_VERIFY ON
        SHOW_PROGRESS
        STATUS CGLTF_DOWNLOAD_STATUS
    )

    list(GET CGLTF_DOWNLOAD_STATUS 0 CGLTF_DOWNLOAD_CODE)

    if(NOT CGLTF_DOWNLOAD_CODE EQUAL 0)
        file(REMOVE "${CGLTF_HEADER}.tmp")
        message(FATAL_ERROR
            "Failed to download cgltf: ${CGLTF_DOWNLOAD_STATUS}"
        )
    endif()

    file(RENAME "${CGLTF_HEADER}.tmp" "${CGLTF_HEADER}")
endif()

## ----------------------------------------------------------------------------
## Dependency Collection (Part 2 | Now with if statements!)
## ----------------------------------------------------------------------------

if(COSMIC_GRAPHICS_BACKEND STREQUAL "SDL")
    message(STATUS "Building Cosmic with an SDL backend...")

    FetchContent_Declare(
        sdl3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.20
        SYSTEM
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(sdl3)

elseif(COSMIC_GRAPHICS_BACKEND STREQUAL "Metal")
    message(STATUS "Building Cosmic with the Metal backend & enabling Swift")

    enable_language(Swift)

    find_library(COSMIC_METAL_FRAMEWORK Metal REQUIRED)
    find_library(COSMIC_METALKIT_FRAMEWORK MetalKit REQUIRED)
    find_library(COSMIC_FOUNDATION_FRAMEWORK Foundation REQUIRED)
    find_library(COSMIC_QUARTZCORE_FRAMEWORK QuartzCore REQUIRED)
elseif(COSMIC_GRAPHICS_BACKEND STREQUAL "Vulkan")
    if(APPLE)
        message(FATAL_ERROR
            "Cosmic does not support Vulkan on Apple platforms via MoltenVK."
        )
    endif()

    find_package(Vulkan REQUIRED)
endif()

## ----------------------------------------------------------------------------
## Source and Header Collection
## ----------------------------------------------------------------------------

file(GLOB_RECURSE COSMIC_CORE_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/source/core/*.c"
    "${PROJECT_SOURCE_DIR}/source/core/*.cpp"
)

file(GLOB_RECURSE COSMIC_PUBLIC_HEADERS
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/include/cosmic/*.h"
    "${PROJECT_SOURCE_DIR}/include/cosmic/*.hpp"
)

## Collect only the active graphics backend.
string(TOLOWER "${COSMIC_GRAPHICS_BACKEND}" COSMIC_BACKEND_DIR)

file(GLOB_RECURSE COSMIC_BACKEND_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/source/backends/${COSMIC_BACKEND_DIR}/*.c"
    "${PROJECT_SOURCE_DIR}/source/backends/${COSMIC_BACKEND_DIR}/*.cpp"
)

if(COSMIC_GRAPHICS_BACKEND STREQUAL "Metal")
    file(GLOB_RECURSE COSMIC_SWIFT_SOURCES
        CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/source/backends/metal/*.swift"
    )
endif()

set(COSMIC_SOURCES
    ${COSMIC_CORE_SOURCES}
    ${COSMIC_BACKEND_SOURCES}
    ${COSMIC_PUBLIC_HEADERS}
)

## ----------------------------------------------------------------------------
## Cosmic Engine Target
## ----------------------------------------------------------------------------

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(cosmic SHARED ${COSMIC_SOURCES})
add_library(Cosmic::Cosmic ALIAS cosmic)
set_target_properties(cosmic PROPERTIES
    EXPORT_COMPILE_COMMANDS ON
)

target_include_directories(cosmic
    PUBLIC
        "${PROJECT_SOURCE_DIR}/include"
    PRIVATE
        "${PROJECT_SOURCE_DIR}/source"
)

target_include_directories(cosmic SYSTEM PRIVATE
    "${CGLTF_INCLUDE_DIR}"
)

include("${PROJECT_SOURCE_DIR}/cmake/GenerateObjHeader.cmake")

list(LENGTH COSMIC_OBJECT_HEADERS COSMIC_OBJECT_HEADER_COUNT)

message(STATUS
    "Generated Object.hpp with ${COSMIC_OBJECT_HEADER_COUNT} headers."
)

target_compile_features(cosmic
    PUBLIC
        c_std_17
        cxx_std_23
)

target_link_libraries(cosmic
    PRIVATE
        miniaudio
        Jolt
        zlibstatic
        glm::glm
)

if(NOT COSMIC_BUILD_EDITOR)
    target_compile_definitions(cosmic
        PUBLIC
            COSMIC_BUILD_LIBRARY
    )
else()
    target_compile_definitions(cosmic
        PUBLIC
            COSMIC_BUILD_EDITOR
    )
endif()

if(COSMIC_GRAPHICS_BACKEND STREQUAL "Metal")
    target_compile_definitions(cosmic
        PUBLIC
            COSMIC_GRAPHICS_BACKEND_METAL
    )
elseif(COSMIC_GRAPHICS_BACKEND STREQUAL "SDL")
    target_compile_definitions(cosmic
        PUBLIC
            COSMIC_GRAPHICS_BACKEND_SDL
    )
elseif(COSMIC_GRAPHICS_BACKEND STREQUAL "Vulkan")
    target_compile_definitions(cosmic
        PUBLIC
            COSMIC_GRAPHICS_BACKEND_VULKAN
    )
endif()

set_target_properties(cosmic PROPERTIES
    OUTPUT_NAME "cosmic"
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
    POSITION_INDEPENDENT_CODE ON
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

## ----------------------------------------------------------------------------
## Cosmic Editor Target (Optional)
## ----------------------------------------------------------------------------

if(COSMIC_BUILD_EDITOR)
    message(STATUS "Cosmic editor enabled.")

    file(GLOB_RECURSE COSMIC_EDITOR_SOURCES
        CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/source/editor/*.c"
        "${PROJECT_SOURCE_DIR}/source/editor/*.cpp"
    )

    add_executable(cosmic-editor ${COSMIC_EDITOR_SOURCES})

    target_link_libraries(cosmic-editor
        PRIVATE
            Cosmic::Cosmic
    )

    set_target_properties(cosmic-editor PROPERTIES
        OUTPUT_NAME "cosmic-editor"
    )
else()
    message(STATUS "Cosmic editor disabled.")
endif()

## ----------------------------------------------------------------------------
## Graphics Backend Configuration
## ----------------------------------------------------------------------------

if(COSMIC_GRAPHICS_BACKEND STREQUAL "SDL")
    target_link_libraries(cosmic
        PRIVATE
            SDL3::SDL3
    )

    target_compile_definitions(cosmic
        PRIVATE
            COSMIC_BACKEND_SDL
    )

elseif(COSMIC_GRAPHICS_BACKEND STREQUAL "Metal")
    target_compile_definitions(cosmic
        PRIVATE
            COSMIC_BACKEND_METAL
    )

    target_link_libraries(cosmic
        PRIVATE
            ${COSMIC_METAL_FRAMEWORK}
            ${COSMIC_METALKIT_FRAMEWORK}
            ${COSMIC_FOUNDATION_FRAMEWORK}
            ${COSMIC_QUARTZCORE_FRAMEWORK}
    )

    if(COSMIC_SWIFT_SOURCES)
        add_library(cosmic-metal-swift STATIC
            ${COSMIC_SWIFT_SOURCES}
        )

        set_target_properties(cosmic-metal-swift PROPERTIES
            EXPORT_COMPILE_COMMANDS OFF
        )

        ## Allow Swift to discover Cosmic's native C++ module
        target_include_directories(cosmic-metal-swift
            PRIVATE
                "${PROJECT_SOURCE_DIR}/include"
        )

        ## We need these so swiftc can actually use Cosmic as a module
        target_compile_options(cosmic-metal-swift
            PRIVATE
                -cxx-interoperability-mode=default
                "SHELL:-Xcc -std=c++23"
                "SHELL:-Xcc -DCOSMIC_GRAPHICS_BACKEND_METAL=1"
        )

        # We need this to properly link Swift to C++
        execute_process(
            COMMAND "${CMAKE_Swift_COMPILER}" -print-target-info
            OUTPUT_VARIABLE COSMIC_SWIFT_TARGET_INFO
            OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY
        )

        string(JSON COSMIC_SWIFT_RUNTIME_PATHS
            GET "${COSMIC_SWIFT_TARGET_INFO}"
            paths runtimeLibraryPaths
        )

        string(JSON COSMIC_SWIFT_RUNTIME_PATH_COUNT
            LENGTH "${COSMIC_SWIFT_RUNTIME_PATHS}"
        )

        if(COSMIC_SWIFT_RUNTIME_PATH_COUNT GREATER 0)
            math(EXPR COSMIC_SWIFT_LAST_PATH
                "${COSMIC_SWIFT_RUNTIME_PATH_COUNT} - 1"
            )

            foreach(INDEX RANGE ${COSMIC_SWIFT_LAST_PATH})
                string(JSON SWIFT_LIB_PATH
                    GET "${COSMIC_SWIFT_RUNTIME_PATHS}" ${INDEX}
                )

                target_link_directories(cosmic-metal-swift
                    INTERFACE "${SWIFT_LIB_PATH}"
                )
            endforeach()
        endif()

        target_link_libraries(cosmic-metal-swift
            PRIVATE
                ${COSMIC_METAL_FRAMEWORK}
                ${COSMIC_METALKIT_FRAMEWORK}
                ${COSMIC_FOUNDATION_FRAMEWORK}
                ${COSMIC_QUARTZCORE_FRAMEWORK}
        )

        target_link_libraries(cosmic
            PRIVATE
                cosmic-metal-swift
        )
    endif()
endif()

## ----------------------------------------------------------------------------
## Build Output Configuration
## ----------------------------------------------------------------------------

set_target_properties(cosmic PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
    POSITION_INDEPENDENT_CODE ON
    WINDOWS_EXPORT_ALL_SYMBOLS ON
    LINKER_LANGUAGE CXX
)

if(COSMIC_BUILD_EDITOR)
    set_target_properties(cosmic-editor PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
    )
endif()

## ----------------------------------------------------------------------------
## Configuration Summary
## ----------------------------------------------------------------------------

message(STATUS "")
message(STATUS "Cosmic ${PROJECT_VERSION}")
message(STATUS "  Target system:    ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Architecture:     ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "  Graphics backend: ${COSMIC_GRAPHICS_BACKEND}")
message(STATUS "  Build editor:     ${COSMIC_BUILD_EDITOR}")
message(STATUS "  C standard:       ${CMAKE_C_STANDARD}")
message(STATUS "  C++ standard:     ${CMAKE_CXX_STANDARD}")
message(STATUS "")