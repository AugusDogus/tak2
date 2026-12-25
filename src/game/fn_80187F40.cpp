#include "port/types.h"
struct View {
    U8 pad00[0x34];
    F32 lo;    // 0x34
    F32 range; // 0x38
    F32 scale; // 0x3c
    U8 pad40[0x5c];
    F32 z;     // 0x9c
    F32 sz;    // 0xa0
};
extern "C" void fn_80187F40(View* p, int keep, float a, float b, float c)
{
    float t;
    if (keep) t = (p->z - p->lo) / p->range;
    p->lo = a;
    p->range = b - a;
    p->scale = c / b;
    if (keep) {
        if (!(t >= 0.0f)) t = 0.0f;
        if (!(t <= 1.0f)) t = 1.0f;
        p->z = t * p->range + p->lo;
        p->sz = p->scale * p->z;
    }
}
