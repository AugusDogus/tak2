#include "port/types.h"
struct X { char d[0x14]; };
extern "C" X* fn_80263E80(X*, void*);
extern "C" X* fn_80261D6C(void* p)
{
    return fn_80263E80(new X, p);
}
