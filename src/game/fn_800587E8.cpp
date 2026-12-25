#include "port/types.h"
extern "C" {
extern F32 lbl_8035036C[];
void BaseMenu_Transition(void*, float, int);
}

extern "C" void fn_800587E8(char* w) { BaseMenu_Transition(w + 0x6da4, lbl_8035036C[0], 0); }
