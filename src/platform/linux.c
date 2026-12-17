#include "platform.h"

#include <sys/mman.h>


static int mem_attr_to_linux(enum MemoryAttributeFlags x)
{
    int attr = PROT_NONE;
    if (x & MEMATTR_READ)    attr |= PROT_READ;
    if (x & MEMATTR_WRITE)   attr |= PROT_WRITE;
    if (x & MEMATTR_EXECUTE) attr |= PROT_EXEC;
    return attr;
}


void* platform_mem_alloc(size_t size)
{
    void* buf = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return buf == MAP_FAILED ? nullptr : buf;
}
int platform_mem_attr(void* addr, size_t size, enum MemoryAttributeFlags attr)
{
    return mprotect(addr, size, mem_attr_to_linux(attr)) == 0;
}
void platform_mem_free(void* addr, size_t size)
{
    munmap(addr, size);
}
