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

import Foundation
import Metal
import QuartzCore
import CosmicNative

// Class name matches the C++ by convention, technically does not need to.
// TODO: document this ASAP
final class CGraphicsCtxImpl {
    let device: any MTLDevice
    let commandQueue: any MTLCommandQueue
    let uuid: UUID
    let sysFlags: UInt64
    
    var status: UInt32
    var commandBuffer: (any MTLCommandBuffer)?

    // Creates the Metal device + queues, hands them over + args from caller to self
    init?(sysFlags: UInt64) {
        guard let device = MTLCreateSystemDefaultDevice(),
            let queue = device.makeCommandQueue()
        else {
            return nil
        }

        self.device = device
        self.commandQueue = queue
        self.uuid = UUID()
        self.sysFlags = sysFlags
        self.status = 
            CosmicNative.CTX_OK.rawValue | CosmicNative.CTX_READY.rawValue
    }

    // Starts a new Metal frame for all your rendering needs.
    func startFrame() {}

    // Ends an existing frame, quite important to do this!
    func endFrame() {}
}
