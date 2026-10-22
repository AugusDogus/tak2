#include "port/types.h"
extern "C" {
void fn_80139698(int);
}
extern "C" void fn_80182878(int a, int b, int c) { fn_80139698(c); }
