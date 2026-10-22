#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D30B4(char* p, F32* a, F32* b) { *a = F(float, p, 0x44); *b = F(float, p, 0x48); }
