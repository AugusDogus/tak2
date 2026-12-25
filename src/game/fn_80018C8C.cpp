#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* ts_PopActor(void*, void*, int); void ts_PushFloat(void*, void*, float); }
extern "C" void Avatar__GetHeading(void* a, void* b) { ts_PushFloat(a, b, F(float, ts_PopActor(a, b, 0), 0x36c)); }
