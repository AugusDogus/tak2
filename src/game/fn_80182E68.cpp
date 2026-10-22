#include "port/types.h"
extern "C" {
void fn_80115D98(int, int);
}
extern "C" void fn_80182E68(int a, int b, int c) { fn_80115D98(c, b); }
