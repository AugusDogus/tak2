#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int EffectHandle__SetFrontPriority(int);
}
extern "C" void fn_802F3990(char* p) { EffectHandle__SetFrontPriority(F(int, p, 0x34)); }
