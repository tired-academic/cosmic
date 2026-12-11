#pragma once

/// Attempts at basic reflection of C++ and C functions
/// SPDX-License-Identifier: zlib
///
/// This is a very long file with a staggering amount of shenanigans.
/// Here be dragons, but across the entire file.

#include <string>
#include <type_traits>

#if defined(__APPLE__) && defined(__clang__)
    static std::string cxxDemangleImpl(std::string_view mangled);

    template<typename F>
    static std::string funcInfoImpl(F function);
#else
    #warning "Unknown target system, reflection macros will not work."
    
    static std::string cxxDemangleImpl(std::string_view mangled)

    template<typename F>
    static std::string funcInfoImpl(F function)
#endif

#define CXX_DEMANGLE(mangled) cxxDemangleImpl(mangled)

#define FUNCINFO(function) funcInfoImpl(function)