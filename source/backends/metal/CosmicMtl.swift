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


// ----------------------------------------------------------------------------
// This section below is exposed to C++ and will get weird.
// Here be dragons, and not ARC managed memory!
// ----------------------------------------------------------------------------

@c
public func cosmic_mtl_create(_ sysFlags: UInt64) -> UnsafeMutableRawPointer? {
    guard let ctx = CGraphicsCtxImpl(sysFlags: sysFlags) else {
        return nil
    }

    return Unmanaged.passRetained(ctx).toOpaque()
}

@c
public func cosmic_mtl_destroy(_ ptr: UnsafeMutableRawPointer?) {
    guard let ptr = ptr else {
        return
    }

    Unmanaged<CGraphicsCtxImpl>
        .fromOpaque(ptr)
        .release()
}


@c
public func cosmic_mtl_get_status(_ ptr: UnsafeMutableRawPointer?) -> UInt32 {
    guard let ptr = ptr else {
        return CosmicNative.CTX_LOST.rawValue
    }

    let ctx = Unmanaged<CGraphicsCtxImpl>
        .fromOpaque(ptr)
        .takeUnretainedValue()

    return ctx.status
}

@c
public func cosmic_mtl_start_frame(_ ptr: UnsafeMutableRawPointer?) {
    guard let ptr = ptr else {
        return
    }

    let ctx = Unmanaged<CGraphicsCtxImpl>
        .fromOpaque(ptr)
        .takeUnretainedValue()

    ctx.startFrame()
}


@c
public func cosmic_mtl_end_frame(_ ptr: UnsafeMutableRawPointer?) {
    guard let ptr = ptr else {
        return
    }

    let ctx = Unmanaged<CGraphicsCtxImpl>
        .fromOpaque(ptr)
        .takeUnretainedValue()

    ctx.endFrame()
}