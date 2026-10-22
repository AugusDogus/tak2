#include "port/types.h"
extern "C" {
void fn_800DD73C(char*, int, int, int);
}
extern "C" void fn_800E15B4(char* p, int pa4, int pa5, int pa6) { fn_800DD73C(p + 0x7c8, pa4, pa5, pa6); }
