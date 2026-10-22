#include "port/types.h"
extern "C" int fn_802FB7BC(void* o, float d);
struct O { char pad[0x2c]; F32 a; F32 b; };
extern "C" int fn_802FB950(O* o, float d, float a, float b) { o->a = o->a + a; o->b = o->b + b; return fn_802FB7BC(o, d); }
