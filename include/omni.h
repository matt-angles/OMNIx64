#ifndef H_OMNI
#define H_OMNI

#include <stdio.h>


typedef struct Omni64 Omni64;
typedef void (fn_void)();

Omni64* o64_load(FILE* f);
void o64_free(Omni64* obj);
fn_void* o64_getsym(Omni64* obj, const char* sym);

#endif
