#include "port/types.h"
extern "C" {
void fn_802D3004(char*, float, float);
}
extern "C" void fn_802CCC54(char* p, float pf1, float pf2) { fn_802D3004(p + 0x14, pf1, pf2); }
