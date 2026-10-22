#include "port/types.h"
extern "C" {
void* fn_801D5FBC(void*, int, int);
void fn_8020B644(void* e);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
extern "C" void fn_801DA488(void* a, int b) { fn_8020B644(fn_801D5FBC(a, b, 0)); }
