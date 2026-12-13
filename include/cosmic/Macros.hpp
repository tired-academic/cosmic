#pragma once

/// Cosmic's Various Utility Macros of Varying Importance
/// SPDX-License-Identifier: zlib
///
/// Utility is extremely important and cool. The C++ preprocessor is also
/// quite useful. Cosmic leverages this quite a lot.

#if defined(_WIN32) || defined(_WIN64)
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif

    #define EXPORT __declspec(dllexport)
    #define HIDDEN
#elif defined(__linux__) || defined(__APPLE__)
    #define EXPORT __attribute__((visibility("default")))
    #define HIDDEN __attribute__((visibility("hidden")))
#else
    #warning "Unknown operating system target?"
    #define EXPORT
    #define HIDDEN
#endif

// You never know when we'll need to force export a C ABI
#if defined(COSMIC_C_API) && defined(__cplusplus)
    #define CAPI extern "C"
    #define CAPI_START extern "C" {
    #define CAPI_END }
#else
    #define CAPI
    #define CAPI_START
    #define CAPI_END
#endif