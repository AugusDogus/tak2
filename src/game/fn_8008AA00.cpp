#include "port/types.h"
extern "C" void* Memset(void*, int, unsigned long) asm("memset");
extern "C" void fn_80190DEC(char*, char*);
extern "C" void fn_8008BA90(char*, char*);
extern "C" void fn_8008AA00(char* p, char* s) { char* d = p + 0x5cc; Memset(d, 0, 0x32); if (s) { fn_80190DEC(d, s); fn_8008BA90(d, p + 0x7ac); } }
