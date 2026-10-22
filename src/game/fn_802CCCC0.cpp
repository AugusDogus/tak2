#include "port/types.h"
extern "C" {
void fn_802D3130(char*, float x, float y);   // x, y (f1/f2) pass through untouched (retlive --args 2026-10-07)
}
extern "C" void fn_802CCCC0(char* p, float x, float y) { fn_802D3130(p + 0x2f20, x, y); }
