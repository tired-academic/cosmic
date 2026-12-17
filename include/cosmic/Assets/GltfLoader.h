#pragma once

/// glTF Model Loader for Cosmic (in C, woah!)
/// SPDX-License-Identifier: zlib
///
/// One of the hilariously few times you will see honest to goodness C code in
/// Cosmic. The glTF loader we wrap is writ in C99, cgltf!
///
/// All honesty, this could absolutely be C++ ... oh well.
///

#include <stddef.h>

#include "cosmic/Macros.h"

#define COSMIC_MODEL_VERSION COSMIC_MAKE_VERSION(0, 1, 0)

// Standard magic number; "COSMCMDL"
// If you are maintaining a fork of Cosmic, you may wish to change this magic number.
#define COSMIC_MODEL_MAGIC 0x434F534D434D444CULL

// Marks the model as unused/deallocated
#define COSMIC_MODEL_MARKED 0xFEFEFEFEFEFEFEFEULL

typedef struct CglTFModel CglTFModel;

// Takes in a relative path to the model file (.gltf/.glb), reads it, validates it, parses it,
// and returns a pointer to that loaded model information, as well as some info provided by
// Cosmic. Returns `NULL` on failure.
EXPORT CglTFModel* loadModelFromPath(const char* path);

// Take a non-null void-pointer + size to model information stored in memory and loads it
// into a `CglTFModel` obeject. Returns `NULL` on failure.
EXPORT CglTFModel* loadModelFromPtr(const void* mem, size_t size);

// Free the model out of system memory.
EXPORT void freeModel(CglTFModel* mdl);

// Return the version number baked into the `CglTFModel` directly.
// You can also technically access this directly via `mdl.version` but you
// will not get the human-friendly version.
EXPORT char* getModelVersion(const CglTFModel* mdl);