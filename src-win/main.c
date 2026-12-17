#include <windows.h>
#include <stdio.h>


int main()
{
    unsigned char* code[6];
    FILE* f = fopen("flat.bin", "rb");
    if (f == nullptr)
    {
        printf("Could not open binary.\n");
        return EXIT_FAILURE;
    }
    fread(code, 6, 1, f);
    fclose(f);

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
