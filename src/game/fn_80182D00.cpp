#include "port/types.h"
extern "C" {
void fn_801151BC(int, int);
}
extern "C" void fn_80182D00(int a, int b, int c) { fn_801151BC(c, b); }
