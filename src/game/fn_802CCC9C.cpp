#include "port/types.h"
extern "C" {
void fn_802D30C8(char*, float, float);
}
extern "C" void fn_802CCC9C(char* p, float pf1, float pf2) { fn_802D30C8(p + 0x2f20, pf1, pf2); }
