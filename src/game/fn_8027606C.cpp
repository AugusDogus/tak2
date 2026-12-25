#include "port/types.h"
extern "C" {
int Database__GetReferencedObject(void*, int);
}
extern "C" int fn_8027606C(void* a) { return Database__GetReferencedObject(a, 0); }
