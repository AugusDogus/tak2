#include "port/types.h"
extern "C" {
void* fn_801D5FBC(void*, int, int);
void fn_80200640(void* e);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void fn_801DE85C(void* a, int b) { fn_80200640(fn_801D5FBC(a, b, 0)); }
