#include <windows.h>
#include <stdio.h>


int main()
{
    /* Code (x64): mov eax, 42; ret; */
    const unsigned char code[6] = {0xB8, 0x2A, 0x00, 0x00, 0x00, 0xC3};

    void* buf = VirtualAlloc(nullptr, 6, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (buf == nullptr)
    {
        printf("Could not allocate memory.\n");
        return EXIT_FAILURE;
    }
    memcpy(buf, code, 6);
    DWORD oldAttr;
    if (VirtualProtect(buf, 6, PAGE_EXECUTE_READ, &oldAttr) == 0)
    {
        printf("Could not make memory executable.\n");
        return EXIT_FAILURE;
    }

    // Cast buf to a runnable function
    int (*fn)() = (int (*)()) buf;
    printf("%d\n", fn());

    VirtualFree(buf, 0, MEM_RELEASE);
}
