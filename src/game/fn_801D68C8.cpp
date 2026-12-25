#include "port/types.h"
extern "C" {
void* ts_PopActor(void*, int, int);
void fn_80252418(void* e);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void Actor__ToNonProtagonistCast(void* a, int b) { fn_80252418(ts_PopActor(a, b, 0)); }
