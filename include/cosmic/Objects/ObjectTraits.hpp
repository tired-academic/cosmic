#pragma once

/// Cosmic Engine Object Traits
/// SPDX-License-Identifier: zlib
///
/// Every derived object from the base Object has custom traits and
/// attributes that are pre-defined by the engine service. This is
/// intentionally not exposed to the developer, not out of fear, but simply
/// because a misconfigured Object derivative shouldn't tear the entire
/// runtime apart in a UB-fueled rampage.
///
/// If a developer wants to, they can fork this repo and add their own
/// tweaks to existing objects, or even entirely new ones the engine has
/// to accomdate. It's not recommended to do this if you're fairly new
/// to C++ development.

// An example of what an ObjTraits struct should look like:
// template<>
// struct ObjTraits<Example>
// {
//     static constexpr bool cloneable = false;
//     static constexpr bool seralisable = false;
//     static constexpr bool interactible = false;
//     static constexpr bool interactive = false;
//     static constexpr bool resource = false;
// }

template<typename T>
struct ObjTraits;

