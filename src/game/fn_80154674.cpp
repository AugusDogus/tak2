#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80153634(int, float);
}
extern "C" void fn_80154674(char* p, float pf1) { fn_80153634(F(int, p, 0x8), pf1); }
