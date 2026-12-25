#include "port/types.h"
extern "C" {
void CMenuItem_SetColor(char*, float, float, float, float);
}
extern "C" void fn_802D079C(char* p, float pf1, float pf2, float pf3, float pf4) { CMenuItem_SetColor(p + 0x5c80, pf1, pf2, pf3, pf4); }
