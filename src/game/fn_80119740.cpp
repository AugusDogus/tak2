#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void SfxLoop_Stop(void*);
extern "C" void fn_80119740(char* p) { if (F(int, p, 0x652c)) SfxLoop_Stop(p + 0x652c); }
