#include "port/types.h"
struct Key { F32 p0, s1, p1, s2, p2, p3, hi, lo; unsigned char type; char pad[3]; };
extern "C" {
extern const F32 lbl_80384140[];
extern const F32 lbl_80384144[];
}
extern "C" float fn_802A4F04(char* o, int idx, float t)
{
    Key* k = (Key*)(o + idx * 0x24 + 0x10);
    float r;
    switch (k->type) {
    case 0: {
        float u = lbl_80384140[0] - t;
        float c3 = lbl_80384144[0];
        r = u * u * u * k->p0 + (u * c3 * u * t) * k->p1 + (u * (t * c3) * t) * k->p2 + t * t * t * k->p3;
        break;
    }
    case 1:
        if (t < k->s1)
            r = k->p0 + (k->p1 - k->p0) * t / k->s1;
        else if (t < k->s2)
            r = k->p1 + (k->p2 - k->p1) * (t - k->s1) / (k->s2 - k->s1);
        else
            r = k->p2 + (k->p3 - k->p2) * (t - k->s2) / (lbl_80384140[0] - k->s2);
        break;
    case 2:
        r = k->p0 + (k->p3 - k->p0) * t;
        break;
    case 3:
        return k->p0;
    default:
        return lbl_80384140[0];
    }
    if (r > k->hi)
        return k->hi;
    if (r < k->lo)
        return k->lo;
    return r;
}
