#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_80211AA0(char* p, float, float); }
extern "C" void fn_80100F10(char* p, float pf1, float pf2) { if (F(int, p, 0x148) == 0x0) fn_80211AA0(p, pf1, pf2); }
