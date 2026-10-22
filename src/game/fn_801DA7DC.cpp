#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float fn_802AB6B8(char*, int);
void fn_8020B614(int, float);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void fn_801DA7DC(char* a, int pa4) { float v = fn_802AB6B8(a, pa4); fn_8020B614(F(int, a, 0xc8), v); }
