#pragma once

/// Cosmic Shader Systems
/// SPDX-License-Identifier: zlib
///
/// All good game engines need shaders! Cosmic uses GLSL style shaders, which
/// are then compiled down to SPIR-V intermediates with the .CSPV file extension.
/// While we recommend glsl, you can use hlsl if you prefer, as long as they are
/// precompiled.
///
/// Cosmic will support both compiling-at-use and pre-compiling shaders.

#include <cstddef>
#include <cstdint>

#include "cosmic/Macros.h"
#include "cosmic/Graphics/Graphics.hpp"

enum class CShaderKind : std::uint8_t
{
    Vertex,
    Fragment,
    Compute,
};

struct CShaderObj;

// Loads a non-compiled blob of shader source code or SPIR-V intermediate
// into an implemented Shader object, returns a pointer to `CShaderObj`.
// `ctx` must be a valid and initialised graphics context.
[[nodiscard]]
EXPORT const CShaderObj* loadShaderFromPath(CGraphicsContext* ctx, const char* path, CShaderKind kind);

// Takes inline shader source code for the native machine and compiles
// it on the fly, returns a pointer to a shader object.
// `ctx` must be a valid and initialised graphics context.
[[nodiscard]]
EXPORT const CShaderObj* loadShaderFromInlineString(CGraphicsContext* ctx, const char* source, CShaderKind kind);

// Loads in a SPIR-V intermediate blob from path, can be `.cspv` or `.spv` as
// long as it's SPIR-V shader intermediate and not some other blob.
// `ctx` must be a valid and initialised graphics context.
[[nodiscard]]
EXPORT const CShaderObj* loadShaderSPIRVFromPath(CGraphicsContext* ctx, const char* path, CShaderKind kind);

// Loads in a SPIR-V intermediate blob from a pointer, returns a properly built
// shader object. Buffer size MUST be in bytes.
// `ctx` must be a valid and initialised graphics context.
[[nodiscard]]
EXPORT const CShaderObj* loadShaderSPIRVFromPointer(CGraphicsContext* ctx, const void* spirv, std::size_t size, CShaderKind kind);

// Destroy a shader object rather than leaving it floating around the heap.
EXPORT void destroyShader(const CShaderObj* shader);