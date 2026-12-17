#include "object.h"

fn_square square;
int square(int x)
{
    return x * x;
}

fn_upper upper;
void upper(char* s)
{
    while (*s != '\0')
    {
        if (*s >= 'a' && *s <= 'z')
            *s = *s - 32;
        s++;
    }
}
