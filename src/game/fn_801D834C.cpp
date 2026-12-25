#include "port/types.h"
extern "C" {
int ts_PopInt(int, int);
int fn_802A4D94(int v);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Actor__KillSwoosh(int pa3, int pa4) { fn_802A4D94(ts_PopInt(pa3, pa4)); }
