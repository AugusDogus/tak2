#include "port/types.h"
extern "C" {
int fn_800748CC(char*);
}
extern "C" int fn_8006CAD8(char* p) { return fn_800748CC(p + 0x20); }
