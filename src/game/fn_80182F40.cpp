#include "port/types.h"
extern "C" {
void fn_80116020(int, int);
}
extern "C" void fn_80182F40(int a, int b, int c) { fn_80116020(c, b); }
