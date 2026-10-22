#include "port/types.h"
extern "C" {
void fn_8003D850(char*);
}
extern "C" void fn_8003DD3C(char* p) { fn_8003D850(p + 0x10); }
