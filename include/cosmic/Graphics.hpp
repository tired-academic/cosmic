#pragma once

/// Cosmic's Backend-Agnostic Graphics Headers
/// SPDX-License-Identifier: zlib
///
/// These are Cosmic's graphics headers, these are meant to be very opaque when
/// compared to their actual per-backend implementation, which you can find in
/// 'source/backends/xxx/*.cpp' or 'source/backends/xxx/*.c'
///
/// This was intentional, as it reduces risk of platform collision. Wherein
/// concepts from, say, Vulkan, would incompatibly overlap with say, Metal.
/// Example: a VkDevice isn't the same as id<MtlDevice>.
///
/// Overall, this is just a contract that platforms need to enforce.
/// And that's pretty cool.

#include <cstdint>
#include <string>

#include "Macros.hpp"

enum CGraphicsSysFlags : std::uint64_t
{
    GSYS_NONE               = 0ULL,
    GSYS_DEBUG              = 1ULL << 0,
    GSYS_VERBOSE            = 1ULL << 1,
    GSYS_RUNTIME_VALIDATION = 1ULL << 2,
    GSYS_HIGH_DPI           = 1ULL << 3,
    GSYS_VSYNC              = 1ULL << 4,
};

enum CGraphicsContextStatus : std::uint32_t
{
    CTX_OK              = 1U << 0,
    CTX_DEVICE_ERROR    = 1U << 1,
    CTX_SYSTEM_ERROR    = 1U << 2,
    CTX_RESOURCE_ERROR  = 1U << 3,
    CTX_READY           = 1U << 4,
    CTX_BUSY            = 1U << 5,
    CTX_LOST            = 1U << 6,
};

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

    std::uint16_t display_index = 0;
};

struct CGraphicsContext
{
    std::uint8_t version;           // API version
    CGraphicsSettings settings;     // Struct holding context settings
};

EXPORT CGraphicsSettings createFromSysInfo();

EXPORT CGraphicsSettings createFromParams(std::string title, std::uint16_t w, std::uint16_t h, std::uint16_t r);

EXPORT CGraphicsContext init(const CGraphicsSettings settings, const std::uint64_t sysFlags);
