#include "port/types.h"
extern "C" {
void* ts_PopActor(void*, int, int);
int fn_8020BE38(void* e);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Simple__DestroyUponTaksDeath(void* a, int b) { fn_8020BE38(ts_PopActor(a, b, 0)); }
