#include "port/types.h"
extern "C" {
void fn_802B24E0(void*, int, int);
}
extern "C" void fn_802C0B7C(void* a, int b) { fn_802B24E0(a, 5, b); }
