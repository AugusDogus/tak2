#include "port/types.h"
extern "C" {
void fn_80138B84(int, int);
}
extern "C" void fn_8018280C(int a, int b, int c) { fn_80138B84(c, b); }
