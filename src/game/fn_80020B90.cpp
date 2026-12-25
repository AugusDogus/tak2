#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gWorld; void fn_8005F40C(int x); }
extern "C" void DinkyTemple__HideSelectionDescription(void) { fn_8005F40C(F(int, gWorld, 0x388c)); }
