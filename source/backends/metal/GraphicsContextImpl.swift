// source/backends/metal/GraphicsContextImpl.swift
//
// The actual implementation of the opaque pointer for Metal devices.
// This contains a lot of bridge glue, and is entirely Metal exclusive.
//
// Fun fact: Swift is managed by reference counting objects, C++ runs on
// hope. Attempting to merge these two safely is not very easy. Let
// this file be a demonstration of such an attempt.
//
// SPDX-License-Identifier: zlib

import Metal
import Foundation
import CosmicNative

