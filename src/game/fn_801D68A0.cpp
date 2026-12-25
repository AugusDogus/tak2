#include "port/types.h"
extern "C" {
void* ts_PopActor(void*, int, int);
void fn_802523D0(void* e);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Actor__ToProtagonistCast(void* a, int b) { fn_802523D0(ts_PopActor(a, b, 0)); }
