#include "port/types.h"
struct O { GP(char) tbl; S32 mode; };
extern "C" {
extern const F32 lbl_8037F058[];
void fn_801C99B4(float, char*, char*, char*, char*, F32*, int);
}
extern "C" float fn_80215838(O* o, float t)
{
    char* tbl = o->tbl;
    int n = *(S32*)(tbl + 0x40);
    int off = n * 0xc + 0x3c;
    char* last = tbl + off;
    if (o->mode == 0) {
        if (!(t < *(F32*)(tbl + off)))
            return ((F32*)last)[1];
    } else {
        float f = *(F32*)(tbl + off);
        if (!(t <= f))
            t = t - f;
    }
    tbl = o->tbl;
    float r = lbl_8037F058[0];
    int i = 3;
    if (i < *(S32*)(tbl + 0x40)) {
        int a = 0x48, b = 0x54, c = 0x60, d = 0x6c;
        F32* p = (F32*)(tbl + 0x6c);
        do {
            float e = *p;
            if (!(e < t)) {
                float t0 = p[-9];
                float len = e - t0;
                float tmp[4];
                int k = 1;
                do {
                    fn_801C99B4((t - t0) / len, o->tbl + a, o->tbl + b, o->tbl + c, o->tbl + d, tmp, 0);
                    t = t + (t - tmp[0]);
                    r = tmp[1];
                    k--;
                } while (k);
                return r;
            }
            i += 3;
            a += 0x24;
            b += 0x24;
            c += 0x24;
            d += 0x24;
            p += 9;
        } while (i < *(S32*)(tbl + 0x40));
    }
    return r;
}
