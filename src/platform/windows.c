#include "platform.h"

#include <windows.h>


static DWORD mem_attr_to_win(enum MemoryAttributeFlags x)
{
    switch (x)
    {
        case MEMATTR_READ:    return PAGE_READONLY;
        case MEMATTR_EXECUTE: return PAGE_EXECUTE;
        case MEMATTR_READ | MEMATTR_WRITE:   return PAGE_READWRITE;
        case MEMATTR_READ | MEMATTR_EXECUTE: return PAGE_EXECUTE_READ;
        case MEMATTR_READ | MEMATTR_WRITE | MEMATTR_EXECUTE: return PAGE_EXECUTE_READWRITE;
        default: return PAGE_NOACCESS;
    }
}


void* platform_mem_alloc(size_t size)
{
    return VirtualAlloc(nullptr, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
}
int platform_mem_attr(void* addr, size_t size, enum MemoryAttributeFlags attr)
{
    DWORD oldAttr;
    return VirtualProtect(addr, size, mem_attr_to_win(attr), &oldAttr);
}
void platform_mem_free(void* addr, size_t)
{
    VirtualFree(addr, 0, MEM_RELEASE);
}
