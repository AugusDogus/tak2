#include "port/types.h"
extern "C" {
void fn_80118CD0(int);
}
extern "C" void fn_80182D90(int a, int b, int c) { fn_80118CD0(c); }
