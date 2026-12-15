#pragma once

/// Vector math wrappers for Cosmic. Math provided by GLM.
/// SPDX-License-Identifier: zlib

#include <cosmic/Macros.hpp>

// Three-dimensional vector, extremely useful in many situations.
struct Vec3
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3() = default;
    constexpr Vec3(float x, float y, float z): x(x), y(y), z(z) {};

    [[nodiscard]]
    constexpr Vec3 operator+(const Vec3& other) const
    {
        return { x + other.x, y + other.y, z + other.z };
    }

    [[nodiscard]]
    constexpr Vec3 operator*(float scalar) const
    {
        return { x * scalar, y * scalar, z * scalar };
    }
};

// Two-dimensional vector, useful in some physics applications.
struct Vec2
{
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2() = default;
    constexpr Vec2(float x, float y): x(x), y(y) {}

    [[nodiscard]]
    constexpr Vec2 operator+(const Vec2& other) const
    {
        return { x + other.x, y + other.y };
    }

    [[nodiscard]]
    constexpr Vec2 operator*(float scalar) const
    {
        return {x * scalar, y * scalar };
    }
};