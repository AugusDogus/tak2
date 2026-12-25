#include "port/types.h"
extern "C" {
void CMenuItem_SetPos(char*, float, float);
}
extern "C" void fn_802CCC54(char* p, float pf1, float pf2) { CMenuItem_SetPos(p + 0x14, pf1, pf2); }
