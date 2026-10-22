#include "port/types.h"
extern "C" {
void fn_800862D4(char*, int);
}
extern "C" void fn_800939A8(char* p, int pa4) { fn_800862D4(p + 0x5cc, pa4); }
