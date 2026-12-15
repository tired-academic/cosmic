#pragma once

/// glTF Model Loader for Cosmic (in C, woah!)
/// SPDX-License-Identifier: zlib
///
/// One of the hilariously few times you will see honest to goodness C code in
/// Cosmic. The glTF loader we wrap is writ in C99, cgltf!
///
/// All honesty, this could absolutely be C++ ... oh well.
///

#include <stdint.h>
#include <stddef.h>

typedef struct CglTFModel CglTFModel;

CglTFModel* loadModelFromPath(const char* path);

CglTFModel* loadModelFromPtr(const void* mem, size_t size);

void freeModel(CglTFModel* mdl);

uint8_t getModelVersion(const CglTFModel* mdl);