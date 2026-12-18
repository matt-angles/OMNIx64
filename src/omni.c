#include "omni.h"

#include "platform/platform.h"
#include <stdlib.h>


struct Omni64 {
    void* buf;
    size_t size;
};

Omni64* o64_load(FILE* f)
{
    struct Omni64* obj = malloc(sizeof(struct Omni64));
    if (obj == nullptr) goto fail0;

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    if (fsize <= 0) goto fail0;
    obj->size = (size_t) fsize;
    fseek(f, 0, SEEK_SET);

    obj->buf = platform_mem_alloc(obj->size);
    if (obj->buf == nullptr) goto fail0;
    if (fread(obj->buf, 1, obj->size, f) != obj->size) goto fail1;
    if (!platform_mem_attr(obj->buf, obj->size, MEMATTR_READ | MEMATTR_EXECUTE)) goto fail1;

    return obj;

fail1:
    platform_mem_free(obj->buf, obj->size);
fail0:
    free(obj);
    return nullptr;
}
void o64_free(struct Omni64* obj)
{
    platform_mem_free(obj->buf, obj->size);
    free(obj);
}
o64_fn* o64_getfn(Omni64* obj, const char* name)
{
    if (name == nullptr)
        return (o64_fn*)(uintptr_t) obj->buf;
    return nullptr; // Not implemented
}
