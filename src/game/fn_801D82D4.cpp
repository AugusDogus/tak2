#include "port/types.h"
extern "C" {
int ts_PopInt(int, int);
void fn_802A4C90(int v);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Actor__ActivateSwoosh(int pa3, int pa4) { fn_802A4C90(ts_PopInt(pa3, pa4)); }
