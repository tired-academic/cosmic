#define CGLTF_IMPLEMENTATION
#include <cgltf.h>

#include "cosmic/Assets/GltfLoader.h"

struct CglTFModel
{
    uint8_t version;
    uint32_t meshCount;
    uint32_t matCount;
    cgltf_data* data;
};

CglTFModel* loadModelFromPath(const char* path)
{

}

CglTFModel* loadModelFromPtr(const void* mem, size_t size)
{

}

void freeModel(CglTFModel* mdl)
{

}

uint8_t getModelVersion(const CglTFModel* mdl)
{

}