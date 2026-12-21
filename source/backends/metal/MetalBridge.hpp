#pragma once

/// Swift/Metal interop boundary. At some point we needed to return to C++.
/// SPDX-License-Identifier: zlib

#include <cstdint>

#pragma region F: CosmicMtl.swift
extern "C"
{
    void* cosmic_mtl_create(std::uint64_t sysFlags);
    void cosmic_mtl_destroy(void* ptr);
    std::uint32_t cosmic_mtl_display_width();
    std::uint32_t cosmic_mtl_display_height();
    double cosmic_mtl_display_refresh_rate();

    std::uint32_t cosmic_mtl_get_status(void* ptr);

    void cosmic_mtl_start_frame(void* ptr);
    void cosmic_mtl_end_frame(void* ptr);
}
#pragma endregion

#pragma region F: ShadersImpl.swift
extern "C"
{
    void* cosmic_mtl_compile_shader_source(const char* source);
}
#pragma endregion