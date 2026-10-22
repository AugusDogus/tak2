#include "port/types.h"
extern "C" { int fn_80190E70(const char*); char* fn_80190DEC(char*, const char*); }
// Append a copy of `s` to the char* array *arr (count in *n).
extern "C" void fn_801B5A18(void*, const char* s, char*** arr, S32* n) {
    GP(char)* na = (GP(char)*)new char[(*n + 1) * 4];
    int i;
    for (i = 0; i < *n; i++) na[i] = (*arr)[i];
    na[i] = new char[fn_80190E70(s) + 1];
    fn_80190DEC(na[i], s);
    if (*arr) delete[] *arr;
    *arr = na;
    *n = *n + 1;
}
