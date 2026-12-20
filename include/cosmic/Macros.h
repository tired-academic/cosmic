#pragma once

/// Cosmic's Various Utility Macros of Varying Importance
/// SPDX-License-Identifier: zlib
///
/// Utility is extremely important and cool. The C++ preprocessor is also
/// quite useful. Cosmic leverages this quite a lot.
///
/// This header has been renamed to .H as part of a naming scheme change
/// within Cosmic itself!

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

#if defined(COSMIC_GRAPHICS_BACKEND_VULKAN) && \
    (defined(_WIN32) || defined(__linux__))
    #define SHADER_LANG "hlsl"
#elif defined(COSMIC_GRAPHICS_BACKEND_SDL) && \
    (defined(__APPLE__) || defined(_WIN32) || defined(__linux__))
    #define SHADER_LANG "glsl"
#elif defined(COSMIC_GRAPHICS_BACKEND_METAL) && defined(__APPLE__)
    #define SHADER_LANG "msl"
#else
    #error "Unsupported graphics backend and platform combination."
#endif

#define COSMIC_MAKE_VERSION(major, minor, patch) \
    ((((uint32_t)(major) & 0xFFu) << 24) |       \
     (((uint32_t)(minor) & 0xFFu) << 16) |       \
     ((uint32_t)(patch) & 0xFFFFu))

#define COSMIC_VERSION_MAJOR(version) \
    (((version) >> 24) & 0xFFu)

#define COSMIC_VERSION_MINOR(version) \
    (((version) >> 16) & 0xFFu)

#define COSMIC_VERSION_PATCH(version) \
    ((version) & 0xFFFFu)