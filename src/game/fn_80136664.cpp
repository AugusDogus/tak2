#include "port/types.h"
extern "C" {
void fn_8015BE24(char*, float);
}
extern "C" void fn_80136664(char* p, float pf1) { fn_8015BE24(p + 0xac8, pf1); }
