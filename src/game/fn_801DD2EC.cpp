#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(char*, int);
void CMover_MoveForward(int, float);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Mover__MoveForward(char* a, int pa4) { float v = ts_PopFloat(a, pa4); CMover_MoveForward(F(int, a, 0xc8), v); }
