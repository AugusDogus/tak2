#include "port/types.h"
typedef GP(char) Str;
extern "C" U32 fn_80190E70(const char*);
extern "C" char* fn_80190DEC(char*, const char*);
// arr is a guest cell holding the array pointer: GP(Str)* (a plain Str** read 8 host bytes; hostdiff 2026-10-07)
extern "C" void fn_8017F3E4(char* self, const char* s, GP(Str)* arr, S32* n) { Str* na = new Str[*n + 1]; int i; for (i = 0; i < *n; i++) na[i] = (*arr)[i]; na[i] = new char[fn_80190E70(s) + 1]; fn_80190DEC(na[i], s); if (*arr) delete[] (Str*)*arr; *arr = na; (*n)++; }
