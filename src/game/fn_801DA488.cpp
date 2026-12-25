#include "port/types.h"
extern "C" {
void* ts_PopActor(void*, int, int);
void fn_8020B644(void* e);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Simple__ActorDestroyShadow(void* a, int b) { fn_8020B644(ts_PopActor(a, b, 0)); }
