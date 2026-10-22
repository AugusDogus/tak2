#include "port/types.h"
extern "C" {
void fn_802B24E0(void*, int, int);
}
extern "C" void fn_802C0BA4(void* a, int b) { fn_802B24E0(a, 6, b); }
