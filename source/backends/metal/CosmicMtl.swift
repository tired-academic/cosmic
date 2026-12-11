// source/backends/metal/CosmicMtl.swift
//
// This is the implementation for Cosmic's Metal backend. This can only work on
// macOS or other Apple-based targets. I've not tested this on anything other
// than the latest macOS Tahoe. It's written in Swift since it is better
// accomodating for those already in the macOS system, and I would rather this
// over Objective-C++ any day of the week.
//
// SPDX-License-Identifier: zlib

import Metal
import Foundation
import CosmicNative

public func isDeviceAvailable() -> Bool {
    return MTLCreateSystemDefaultDevice() != nil
}

public func getContextStatus() -> CosmicNative.CGraphicsContextStatus {
    return CosmicNative.CTX_OK
}