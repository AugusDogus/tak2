#include "port/types.h"
extern "C" {
void fn_80118D64(int);
}
extern "C" void fn_80182DB4(int a, int b, int c) { fn_80118D64(c); }
