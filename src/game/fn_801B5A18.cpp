#include "port/types.h"
extern "C" { int strlen(const char*); char* strcpy(char*, const char*); }
static inline void CopyString(GP(char)& d, const char* s) {
    d = new char[strlen(s) + 1];
    strcpy(d, s);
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
