#pragma once

/// Swift/Metal interop boundry. At some point we needed to return to C++.
/// SPDX-License-Identifier: zlib

#include <cstdint>

extern "C" {
    
    #pragma region window + ctx
    void* cosmic_mtl_create(std::uint64_t sysFlags);
    void cosmic_mtl_destroy(void* ptr);
    std::uint32_t cosmic_mtl_display_width();
    std::uint32_t cosmic_mtl_display_height();
    double cosmic_mtl_display_refresh_rate();

    #pragma region ctx status
    std::uint32_t cosmic_mtl_get_status(void* ptr);

    #pragma region draw funcs
    void cosmic_mtl_start_frame(void* ptr);
    void cosmic_mtl_end_frame(void* ptr);
}