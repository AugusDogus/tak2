#include "port/types.h"
extern "C" {
void EzString__Assign(char*, int);
}
extern "C" void fn_802C9994(char* p, int pa4) { EzString__Assign(p + 0x78, pa4); }
