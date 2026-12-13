#pragma once

/// Cosmic Engine Object Traits
/// SPDX-License-Identifier: zlib
///
/// Every derived object from the base Object has custom traits and
/// attributes that are pre-defined by the engine service. This is
/// intentionally not exposed to the developer, not out of fear, but simply
/// because a misconfigured Object derivative shouldn't tear the entire
/// runtime apart in a UB-fueled rampage.

#include <memory>
#include <cstdint>
#include <type_traits>

template<typename T>
struct ObjTraits;