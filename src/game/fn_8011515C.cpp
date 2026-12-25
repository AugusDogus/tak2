#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int ts_GetVarInt(void*, int, int);
extern "C" int AvatarGetScriptVarInt(char* a, int b, int c) { return ts_GetVarInt(F(void*, a, 0x80), c, b); }
