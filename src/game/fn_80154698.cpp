#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80153A68(int);
}
extern "C" void fn_80154698(char* p) { fn_80153A68(F(int, p, 0x8)); }
