#include "port/types.h"
extern "C" {
void fn_8023DEF8(char*);
}
extern "C" void fn_80253EE0(char* p) { fn_8023DEF8(p + 0x68); }
