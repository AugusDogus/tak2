#include "port/types.h"
extern "C" {
void fn_80144CFC(int);
}
extern "C" void fn_801825D0(int a, int b, int c) { fn_80144CFC(c); }
