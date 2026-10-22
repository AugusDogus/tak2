#include "port/types.h"
extern "C" {
void fn_802D32EC(char*, float, float, float, float);
}
extern "C" void fn_802CED8C(char* p, float pf1, float pf2, float pf3, float pf4) { fn_802D32EC(p + 0x5c80, pf1, pf2, pf3, pf4); }
