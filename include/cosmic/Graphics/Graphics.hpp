#pragma once

/// Cosmic's Backend-Agnostic Graphics Headers
/// SPDX-License-Identifier: zlib
///
/// These are Cosmic's graphics headers, these are meant to be very opaque when
/// compared to their actual per-backend implementation, which you can find in
/// 'source/backends/xxx/*.cpp' or 'source/backends/xxx/*.c'
/// Or 'source/backends/metal/*.swift' if you're working in macOS.
///
/// This was intentional, as it reduces risk of platform collision. Wherein
/// concepts from, say, Vulkan, would incompatibly overlap with say, Metal.
/// Example: a VkDevice isn't the same as id<MtlDevice>.
///
/// Overall, this is just a contract that platforms need to enforce.
/// And that's pretty cool.

#include <cstdint>
#include <string>

#include "cosmic/Macros.hpp"

enum CGraphicsSysFlags : std::uint64_t
{
    GSYS_UNUSED             = 0ULL,
    GSYS_DEBUG              = 1ULL << 0,
    GSYS_VERBOSE            = 1ULL << 1,
    GSYS_RUNTIME_VALIDATION = 1ULL << 2,
    GSYS_HIGH_DPI           = 1ULL << 3,
    GSYS_VSYNC              = 1ULL << 4,
};

enum CGraphicsContextStatus : std::uint32_t
{
    CTX_UNUSED          = 0U,
    CTX_OK              = 1U << 0,
    CTX_DEVICE_ERROR    = 1U << 1,
    CTX_SYSTEM_ERROR    = 1U << 2,
    CTX_RESOURCE_ERROR  = 1U << 3,
    CTX_READY           = 1U << 4,
    CTX_BUSY            = 1U << 5,
    CTX_LOST            = 1U << 6,
    CTX_OFFLINE         = 1U << 7,
};

// Forward declare, this is filled out by the per-platform bits.
struct CGraphicsCtxImpl;

struct CGraphicsSettings
{
    const char* title = "Cosmic Application";

    std::uint16_t width = 1280;
    std::uint16_t height = 720;
    std::uint16_t refresh_rate = 30;

    std::uint16_t min_width = 0;
    std::uint16_t min_height = 0;

    std::uint8_t msaa_samples = 1;

    std::uint8_t colour_bits = 32;
    std::uint8_t depth_bits = 24;
    std::uint8_t stencil_bits = 8;
};

struct CGraphicsContext
{
    std::string name;                   // Human-readable name, "Mtl", "SDL", "Dx12", etc.
    std::string uuid;                   // UUIDv4 just in case we allow multiple contexts at once
    CGraphicsSettings settings;         // Struct holding context settings
    CGraphicsCtxImpl* impl = nullptr;   // Opaque pointer to the platform guts
    CGraphicsContextStatus status;      // All important status flags, updated almost all the time.
};

// This does hardware detection magic with the backend impl and system info.
// This is all on a best-effort basis. Initalizing with custom parameters
// should be preferred where it is possible.
EXPORT CGraphicsSettings createFromHardware();

// Creates a graphics context based on provided params plus flags. Both are
// optional, if `settings` is a null pointer, it will do best-effort automatic
// creation. If no flags are passed in, no special flags will be applied.
EXPORT CGraphicsContext init(const CGraphicsSettings* settings = nullptr, std::uint64_t sysFlags = 0ULL);

// Deletes the context from memory, does not return anything. Do not free any contexts
// manually, let the engine take care of them.
EXPORT void destroy(CGraphicsContext* ctx);

// Simple checks on the parameters and returns a boolean result.
EXPORT bool valid(const CGraphicsSettings* settings);

EXPORT void startFrame(CGraphicsContext* ctx);

EXPORT void endFrame(CGraphicsContext* ctx);
