#include "port/types.h"
extern "C" {
void fn_80115204(int, int);
}
extern "C" void fn_80182D48(int a, int b, int c) { fn_80115204(c, b); }
