#include "port/types.h"
extern "C" void* Memset(void*, int, unsigned long) asm("memset");
extern "C" void fn_80190DEC(char*, char*);
extern "C" void fn_8008AA60(char* p, char* a, char* b) { char* d2 = p + 0x630; char* d1 = p + 0x5fe; Memset(d1, 0, 0x32); Memset(d2, 0, 0x32); if (a) fn_80190DEC(d1, a); if (b) fn_80190DEC(d2, b); }
