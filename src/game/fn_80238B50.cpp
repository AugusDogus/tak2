#include "port/types.h"
extern "C" {
int MemFree(int);
}
extern "C" int fn_80238B50(int pa3) { return MemFree(pa3); }
