## Cosmic root CMakeLists.txt
## SPDX-License-Identifier: zlib

cmake_minimum_required(VERSION 3.30)
project(Cosmic
    VERSION 0.1.0
    LANGUAGES C CXX
)

if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/.cdone")
    if (APPLE OR LINUX)
        message(FATAL_ERROR 
            "The .cdone flag is missing. Please run the relevant setup script:"
            "\nsh ./setup.sh"
        )
    elseif(WIN32)
        message(FATAL_ERROR 
            "The .cdone flag is missing. Please run the relevant setup script:"
            "\ncmd /c .\\setup.cmd (powershell) OR setup (command prompt)"
        )
    endif()
endif()

if(NOT IS_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/vendor")
    message(FATAL_ERROR "The vendor path is missing, did the setup script not run?")
endif()

if(NOT IS_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/generated")
    message(FATAL_ERROR "The generated source files are missing, did the setup script not run?")
endif()