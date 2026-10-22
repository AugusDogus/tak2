#include "port/types.h"
extern "C" { float fn_802AB6B8(void* a, void*); float fn_8018CF54(float x); void fn_802AB5A4(void* a, void* b, float f); }
extern "C" void fn_801E0C24(void* a, void* b) { fn_802AB5A4(a, b, fn_8018CF54(fn_802AB6B8(a, b))); }
