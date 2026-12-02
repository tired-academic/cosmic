## Cosmic root CMakeLists.txt
## SPDX-License-Identifier: zlib

cmake_minimum_required(VERSION 3.30..4.0)
project(Cosmic
    VERSION 0.1.0
    LANGUAGES C CXX
)

## Adding the editor will considerably slow down 
option(COSMIC_EDITOR "Builds the full editor suite rather than just the libraries." NO)

## Every little warning and nit is an error, not recommended generally
option(COSMIC_WERROR "Adds -Werror or /WX to the compiler to catch all warnings as errors." NO)

include(FetchContent)