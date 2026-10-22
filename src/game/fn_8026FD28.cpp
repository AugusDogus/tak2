#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Box { V3 lo, hi; };
extern "C" int fn_8026FD28(Box* a, Box* b, Box* out)
{
    if (a->hi.x < b->lo.x || a->lo.x > b->hi.x || a->hi.z < b->lo.z || a->lo.z > b->hi.z || a->hi.y < b->lo.y || !(a->lo.y <= b->hi.y))
        return 0;
    if (out) {
        float x = b->lo.x;
        if (a->lo.x > x)
            x = a->lo.x;
        float y = b->lo.y;
        if (a->lo.y > y)
            y = a->lo.y;
        float z = b->lo.z;
        if (a->lo.z > z)
            z = a->lo.z;
        V3 lo(x, y, z);
        out->lo = lo;
        float hx = b->hi.x;
        if (!(a->hi.x >= hx))
            hx = a->hi.x;
        float hy = b->hi.y;
        if (!(a->hi.y >= hy))
            hy = a->hi.y;
        float hz = b->hi.z;
        if (!(a->hi.z >= hz))
            hz = a->hi.z;
        V3 hi(hx, hy, hz);
        out->hi = hi;
    }
    return 1;
}
