#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void ts_SetVarFloat(void*, int, int, float);
extern "C" void AvatarSetScriptVarFloat(char* a, int b, float pf1, int c) { ts_SetVarFloat(F(void*, a, 0x80), c, b, pf1); }
