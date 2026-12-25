#include "port/types.h"
extern "C" int MemFree(char*);
extern "C" int fn_801AD004(int a, char* p) { MemFree(p - 0x20); return 0; }
