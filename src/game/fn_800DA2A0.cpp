#include "port/types.h"
struct S { char pad[0x4c]; S32 a[4]; };
extern "C" int fn_800DA2A0(S* p, int i) { return p->a[i] != 0; }
