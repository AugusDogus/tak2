#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802B0D28(void*);
extern "C" void fn_8026F764(char* p) { if (F(void*, p, 0x174)) fn_802B0D28(F(void*, p, 0x174)); }
