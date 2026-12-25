#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void AnimScript__RunActorThread(int);
}
extern "C" void fn_80204A04(char* p) { AnimScript__RunActorThread(F(int, p, 0x80)); }
