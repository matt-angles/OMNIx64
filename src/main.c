#include "omni.h"
#include <stdlib.h>


int main()
{
    FILE* f = fopen("flat.bin", "rb");
    if (f == nullptr)
    {
        printf("Could not open binary file.\n");
        return EXIT_FAILURE;
    }

    Omni64* obj = o64_load(f);
    fclose(f);
    if (obj == nullptr)
    {
        printf("File loading failed.\n");
        return EXIT_FAILURE;
    }

    int (*fn)() = (int (*)()) o64_getfn(obj, nullptr);
    printf("%d\n", fn());
    o64_free(obj);
    return EXIT_SUCCESS;
}
