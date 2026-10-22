#include "port/types.h"
extern "C" float fn_802423F0(void* m, int a, int b, S32* out, int c);
// Returns the hit id when the query's distance is within the radius, else 0.
extern "C" int fn_802005CC(char* o, float r, int a, int b, int c)
{
    int out;
    float d = fn_802423F0(o + 0x40c, a, b, &out, c);
    if (d > r * r) return 0;
    return out;
}
