#include "port/types.h"
extern "C" {
int fn_802AB650(int, int);
void fn_80275DE0(int v);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void fn_801DE4E8(int pa3, int pa4) { fn_80275DE0(fn_802AB650(pa3, pa4)); }
