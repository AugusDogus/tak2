#include "port/types.h"
extern "C" int fn_800B6218(char*);
extern "C" void fn_800B607C(char*);
extern "C" int fn_800B7A1C(char* p, int k) { switch (k) { case 0x3e04: case 0x3e05: case 0x3e06: case 0x4400: case 0x5600: case 0x5601: case 0x5602: case 0x5603: if (fn_800B6218(p)) { fn_800B607C(p); return 1; } } return 0; }
