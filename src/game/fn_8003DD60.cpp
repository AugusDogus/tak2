#include "port/types.h"
extern "C" {
void fn_8003D7D8(char*, int, int);
}
extern "C" void fn_8003DD60(char* p, int pa4, int pa5) { fn_8003D7D8(p + 0x10, pa4, pa5); }
