#include "port/types.h"
// True when the point (second argument) lies strictly inside the box of half-extents (third argument).
extern "C" int fn_8024E5AC(int unused, F32* p, F32* q)
{
    int r = 0;
    if (p[0] > -q[0] && p[1] > -q[1] && p[2] > -q[2] && p[0] < q[0] && p[1] < q[1]) r = p[2] < q[2];
    return r;
}
