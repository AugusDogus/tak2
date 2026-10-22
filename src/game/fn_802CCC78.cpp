#include "port/types.h"
extern "C" {
void fn_802D309C(char*, float, float);
}
extern "C" void fn_802CCC78(char* p, float pf1, float pf2) { fn_802D309C(p + 0x2f20, pf1, pf2); }
