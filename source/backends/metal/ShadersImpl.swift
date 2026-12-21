// source/backends/metal/ShadersImpl.swift
//
// This is how we implement Metal shaders and use the Metal Shading Language
// for Cosmic. This is a Swift implementation through-and-through to keep things
// as native as possible for Metal and macOS consumers of Cosmic.
//
// Doing things this way also avoids metal-cpp, which is cool on paper but
// introduces a superfluous dependency into the already evergrowing tree.
// Still beats Objective-C++.
//
// SPDX-License-Identifier: zlib

import Metal
import Foundation
import CosmicNative
import CoreGraphics

final class CShaderObj {
    let library: MTLLibrary
    let function: MTLFunction
    let kind: CShaderKind

    init?(library: MTLLibrary, function: MTLFunction, kind: CShaderKind) {
        self.library = library
        self.function = function
        self.kind = kind
    }
}

@_cdecl("cosmic_mtl_compile_shader_source")
public func cosmic_mtl_compile_shader_source(_ source: UnsafePointer<CChar>?) -> UnsafeMutableRawPointer? {}
