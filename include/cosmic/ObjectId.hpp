#pragma once

/// Cosmic Object Identification.
/// SPDX-License-Identifier: zlib

#include <cstdint>
#include <random>

typedef std::uint64_t ObjId;

ObjId newRandom();