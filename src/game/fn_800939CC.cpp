#include "port/types.h"
extern "C" {
int fn_80086358(char*, int);
}
extern "C" int fn_800939CC(char* p, int pa4) { return fn_80086358(p + 0x5cc, pa4); }
