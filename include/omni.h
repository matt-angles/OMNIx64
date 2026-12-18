#ifndef H_OMNI
#define H_OMNI

#include <stdio.h>


typedef struct Omni64 Omni64;
typedef void o64_fn();

Omni64* o64_load(FILE* f);
void o64_free(Omni64* obj);
o64_fn* o64_getfn(Omni64* obj, const char* name);

#endif
