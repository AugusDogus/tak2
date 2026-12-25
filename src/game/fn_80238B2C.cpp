#include "port/types.h"
extern "C" {
char* MemAlloc(void*, int);
}
extern "C" char* fn_80238B2C(void* a) { return MemAlloc(a, 32); }
