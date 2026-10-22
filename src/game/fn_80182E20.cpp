#include "port/types.h"
extern "C" {
void fn_80115840(int, int);
}
extern "C" void fn_80182E20(int a, int b, int c) { fn_80115840(c, b); }
