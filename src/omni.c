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

    fseek(f, 0, SEEK_END);
    obj->size = ftell(f);
    fseek(f, 0, SEEK_SET);
    obj->buf = platform_mem_alloc(obj->size);
    fread(obj->buf, obj->size, 1, f);
    platform_mem_attr(obj->buf, obj->size, MEMATTR_READ | MEMATTR_EXECUTE);

    return obj;
}
void o64_free(struct Omni64* obj)
{
    platform_mem_free(obj->buf, obj->size);
    free(obj);
}
fn_void* o64_getsym(Omni64* obj, const char* sym)
{
    if (sym == nullptr)
        return (fn_void*)(uintptr_t)obj->buf;
    return nullptr; // Not implemented
}
