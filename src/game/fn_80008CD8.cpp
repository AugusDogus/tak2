#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* ts_PopActor(void*, void*, int); void ts_PushInt(void*, void*, int); }
// Script: is actor arg0 of type 0xba?
extern "C" void Animal__IsActorExplodingBarrel(void* a, void* b) { ts_PushInt(a, b, F(int, ts_PopActor(a, b, 0), 0x1fc) == 0xba); }
