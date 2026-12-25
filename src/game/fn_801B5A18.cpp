#include "port/types.h"
extern "C" { int fn_80190E70(const char*); char* fn_80190DEC(char*, const char*); }
static inline void CopyString(GP(char)& d, const char* s) {
    d = new char[fn_80190E70(s) + 1];
    fn_80190DEC(d, s);
}
// Append a copy of `s` to the char* array *arr (count in *n).
extern "C" void fn_801B5A18(void*, const char* s, GP(char)** arr, S32* n) {
    GP(char)* na = PORT_NEW_ARR(GP(char), *n + 1);
    int i;
    for (i = 0; i < *n; i++) na[i] = (*arr)[i];
    CopyString(na[i], s);
    if (*arr) delete[] *arr;
    *arr = na;
    ++*n;
}
