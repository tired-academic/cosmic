#pragma once

/// Cosmic's Object Base
/// SPDX-License-Identifier: zlib
///
/// A very important part of the engine, objects! Objects are just about anything
/// that you may interact with in the editor, or within code itself. Generally,
/// an Object is something you create and interact with in the greater context
/// of a Scene in Cosmic.
///
/// Are all extensions of the base object. This is one of the places where you
/// will find the most extensive use of modern, dense C++. Not because it's cool,
/// but because it's a needed evil.
///
/// If you are new to C++, we highly recommend you do some reading on templates
/// and metaprogramming in C++ before you attempt to make medium-large contributions.

#include <string_view>
#include <memory>

#include "cosmic/Objects/ObjectId.hpp"
#include "cosmic/Objects/ObjectTraits.hpp"

// The *Object*, the absolute base for all engine objects. Complicated, weird,
// and uses a lot of modern C++ to work its magic.
template<typename T, typename Allocator = std::allocator<T>>
class Object
{
public:
    Object() = default;

    Object(const Object& other): m_instance(other.m_instance) {}

    const ObjId id = newRandom();

    using Traits = ObjTraits<T>;

    T* operator->() noexcept { return std::addressof(m_instance); }

    const T* operator->() const noexcept { return &m_instance; }

    T& operator*() noexcept { return m_instance; }

    const T& operator*() const noexcept { return m_instance; }

    [[nodiscard]]
    std::string_view repr() const noexcept;

private:
    T m_instance{};
};
