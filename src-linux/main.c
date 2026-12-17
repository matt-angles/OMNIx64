#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main()
{
    const unsigned char code[6] = {0xB8, 0x2A, 0x00, 0x00, 0x00, 0xC3};

    void* buf = mmap(nullptr, 6, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (buf == MAP_FAILED)
    {
        printf("Could not allocate memory.\n");
        return EXIT_FAILURE;
    }
    memcpy(buf, code, 6);
    if (mprotect(buf, 6, PROT_EXEC | PROT_READ) != 0)
    {
        printf("Could not make memory executable.\n");
        return EXIT_FAILURE;
    }

    // Cast buf to a runnable function
    int (*fn)() = (int (*)()) buf;
    printf("%d\n", fn());

    munmap(buf, 6);
}
