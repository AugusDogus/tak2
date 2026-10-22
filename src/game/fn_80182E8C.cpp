#include "port/types.h"
extern "C" {
void fn_80115FBC(int, int);
}
extern "C" void fn_80182E8C(int a, int b, int c) { fn_80115FBC(c, b); }
