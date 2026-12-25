#include "port/types.h"
extern "C" {
void CMenuItem_SetSize(char*, float, float);
}
extern "C" void fn_802CCC78(char* p, float pf1, float pf2) { CMenuItem_SetSize(p + 0x2f20, pf1, pf2); }
