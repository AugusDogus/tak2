#include "port/types.h"
extern "C" {
int ts_PopInt(int, int);
void fn_80275DD0(int v);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Instance__Show(int pa3, int pa4) { fn_80275DD0(ts_PopInt(pa3, pa4)); }
