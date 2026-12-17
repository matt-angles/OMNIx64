#ifndef H_PLATFORM
#define H_PLATFORM

#include <stddef.h>


enum MemoryAttributeFlags {
    MEMATTR_NONE    = 0b000,
    MEMATTR_READ    = 0b001,
    MEMATTR_WRITE   = 0b010,
    MEMATTR_EXECUTE = 0b100
};

void* platform_mem_alloc(size_t size);
int platform_mem_attr(void* addr, size_t size, enum MemoryAttributeFlags attr);
void platform_mem_free(void* addr, size_t size);

#endif
