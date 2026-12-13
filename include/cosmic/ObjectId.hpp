#pragma once

/// Cosmic Object Identification. It's just random numbers.
/// SPDX-License-Identifier: zlib

#include <cstdint>

typedef std::uint64_t ObjId;

inline constexpr ObjId INVALID_OBJ = 0;

[[nodiscard]]
ObjId newRandom();