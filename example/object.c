#include "object.h"


int square(int x)
{
    return x * x;
}

void upper(char* s)
{
    while (*s != '\0')
    {
        if (*s >= 'a' && *s <= 'z')
            *s = *s - 32;
        s++;
    }
}
