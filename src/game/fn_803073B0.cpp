#include "port/types.h"
typedef GP(char) Str;
extern "C" U32 fn_80190E70(const char*);              // strlen
extern "C" char* fn_80190DEC(char*, const char*);     // strcpy
static inline void Dup(Str& d, const char* s) { d = new char[fn_80190E70(s) + 1]; fn_80190DEC(d, s); }
// Append a copy of the string S to the array *ARR of *N strings.
// arr is a guest cell holding the array pointer: GP(Str)* (a plain Str** read 8 host bytes; 2026-10-07)
extern "C" void fn_803073B0(char* self, const char* s, GP(Str)* arr, S32* n) {
    Str* na = new Str[*n + 1];
    int i;
    for (i = 0; i < *n; i++) na[i] = (*arr)[i];
    Dup(na[i], s);
    if (*arr) delete[] (Str*)*arr;
    *arr = na;
    (*n)++;
}
