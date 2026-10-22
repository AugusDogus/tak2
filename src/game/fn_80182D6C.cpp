#include "port/types.h"
extern "C" {
void fn_80115564(int, int);
}
extern "C" void fn_80182D6C(int a, int b, int c) { fn_80115564(c, b); }
