#include "port/types.h"
extern "C" void* Memset(void*, int, unsigned long) asm("memset");
extern "C" char* fn_80190DEC(char*, const char*);
struct O { char pad[0x5fe]; char d1[0x32]; char d2[0x32]; };
extern "C" void fn_8008AA60(O* p, char* a, char* b) { Memset(p->d1, 0, 0x32); Memset(p->d2, 0, 0x32); if (a) fn_80190DEC(p->d1, a); if (b) fn_80190DEC(p->d2, b); }
