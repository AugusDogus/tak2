#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void SfxLoop_Stop(void*);
extern "C" int fn_80146658(char* p) { if (F(int, p, 0x170)) SfxLoop_Stop(p + 0x170); }
