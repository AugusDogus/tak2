#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3010(char* p, F32* a, F32* b) { *a = F(float, p, 0x24); *b = F(float, p, 0x28); }
