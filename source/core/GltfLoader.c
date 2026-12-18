#define CGLTF_IMPLEMENTATION
#include <cgltf.h>

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "cosmic/Assets/GltfLoader.h"

struct CglTFModel
{
    uint32_t version;
    uint64_t magic;
    char modelId[256];
    size_t meshCount;
    size_t matCount;
    cgltf_data* data;
};

// Extraordinarily straightforward helper function, reads `path` and best-effort
// grabs the file name+extension.
static inline const char* extractFileNameFromPath(const char* path)
{
    if (!path)
        return NULL;

    const char* name = path;

    for (const char* p = path; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            name = p + 1;
    }

    return name;
}

EXPORT CglTFModel* loadModelFromPath(const char* path)
{
    cgltf_options options = {0};
    cgltf_data* data = NULL;

    cgltf_result result = cgltf_parse_file(&options, path, &data);

    if (result != cgltf_result_success)
        return NULL;

    result = cgltf_validate(data);

    if (result != cgltf_result_success)
    {
        cgltf_free(data);
        return NULL;
    }

    result = cgltf_load_buffers(&options, data, path);

    if (result != cgltf_result_success)
    {
        cgltf_free(data);
        return NULL;
    }

    CglTFModel* model = calloc(1, sizeof *model);

    if (!model)
    {
        cgltf_free(data);
        return NULL;
    }

    model->magic = COSMIC_MODEL_MAGIC;
    model->version = COSMIC_MODEL_VERSION;
    model->meshCount = data->meshes_count;
    model->matCount = data->materials_count;
    model->data = data;
    snprintf(model->modelId, sizeof model->modelId, "%.246s.%d.cmdl", extractFileNameFromPath(path), model->version);

    return model;
}

EXPORT CglTFModel* loadModelFromPtr(const void* mem, size_t size)
{
    if (!mem || !size)
        return NULL;

    if (size > SIZE_MAX - sizeof(CglTFModel))
        return NULL;

    CglTFModel* model = malloc(sizeof* model + size);

    if (!model)
        return NULL;

    *model = (CglTFModel){0};

    void* source = model + 1;
    memcpy(source, mem, size);

    cgltf_options options = {0};
    cgltf_data* data = NULL;

    cgltf_result result = cgltf_parse(
        &options, source, size, &data
    );

    if (result != cgltf_result_success)
        goto err;

    result = cgltf_load_buffers(&options, data, NULL);

    if (result != cgltf_result_success)
        goto err;

    for (size_t i = 0; i < data->buffers_count; ++i)
    {
        if (!data->buffers[i].data && data->buffers[i].size)
            goto err;
    }

    result = cgltf_validate(data);

    if (result != cgltf_result_success)
        goto err;

    model->magic = COSMIC_MODEL_MAGIC;
    model->version = COSMIC_MODEL_VERSION;
    model->meshCount = data->meshes_count;
    model->matCount = data->materials_count;
    model->data = data;
    return model;

err:
    cgltf_free(data);
    free(model);
    return NULL;
}

EXPORT void freeModel(CglTFModel* model)
{
    if (!model) return;

    model->magic = COSMIC_MODEL_MARKED;

    cgltf_free(model->data);
    free(model);
}

EXPORT char* getModelVersion(const CglTFModel* model)
{
    char* version;
    char* versMajor;
    char* versMinor;
    char* versPatch;

    snprintf(versMajor, sizeof versMajor, "%d.", COSMIC_VERSION_MAJOR(model->version));
    snprintf(versMinor, sizeof versMinor, "%d.", COSMIC_VERSION_MINOR(model->version));
    snprintf(versPatch, sizeof versPatch, "%d", COSMIC_VERSION_PATCH(model->version));
    snprintf(version, sizeof version, "%s%s%s", versMinor, versMinor, versPatch);
    return version;
}

EXPORT uint8_t getModelVersionRaw(const CglTFModel *mdl)
{
    return mdl->version;
}

EXPORT size_t getModelMeshCount(const CglTFModel* mdl)
{
    return mdl->meshCount;
}

EXPORT size_t getModelMaterialCount(const CglTFModel* mdl)
{
    return mdl->matCount;
}

EXPORT const char* getModelId(const CglTFModel* mdl)
{
    return mdl->modelId;
}