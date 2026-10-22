#include "port/types.h"
extern "C" void fn_80178238(char*, char*);
extern "C" void fn_801782D8(char* p, GP(char)* l) { while (*l) { fn_80178238(p, *l); l++; } }
