#include "object.h"

#if defined PLATFORM_WINDOWS
#include <windows.h>
#elif defined PLATFORM_LINUX
#include <dlfcn.h>
#endif

#include <stdio.h>
#include <stdlib.h>


int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        printf("Wrong usage.\n");
        return EXIT_FAILURE;
    }

    fn_square* square = nullptr;
    fn_upper* upper = nullptr;
#if defined PLATFORM_WINDOWS
    HINSTANCE obj = LoadLibrary("libexample_obj.dll");
    if (obj == nullptr)
    {
        printf("Couldn't load library.\n");
        return EXIT_FAILURE;
    }
    square = (fn_square*) GetProcAddress(obj, "square");
    upper = (fn_upper*) GetProcAddress(obj, "upper");
#elif defined PLATFORM_LINUX
    void* obj = dlopen("./libexample_obj.so", RTLD_LAZY);
    if (obj == nullptr)
    {
        printf("Couldn't load library.\n");
        return EXIT_FAILURE;
    }
    square = (fn_square*) dlsym(obj, "square");
    upper = (fn_upper*) dlsym(obj, "upper");
#endif

    if (square == nullptr || upper == nullptr)
    {
        printf("Couldn't load functions.\n");
        return EXIT_FAILURE;
    }

    int n = atoi(argv[1]);
    upper(argv[2]);
    printf("%d %s\n", square(n), argv[2]);

#if defined PLATFORM_WINDOWS
    FreeLibrary(obj);
#elif defined PLATFORM_LINUX
    dlclose(obj);
#endif
    return EXIT_SUCCESS;
}
