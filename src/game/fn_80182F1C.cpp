#include "port/types.h"
extern "C" {
void fn_80116218(int, int);
}
extern "C" void fn_80182F1C(int a, int b, int c) { fn_80116218(c, b); }
