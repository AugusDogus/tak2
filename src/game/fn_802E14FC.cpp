#include "port/types.h"
struct Cell { char pad[0x48]; U32 fl; char pad2[0xdc - 0x4c]; F32 f; };
struct O { char pad[0x8c]; GP(char) p8c; S32 w; S32 h; };
extern "C" {
extern const F32 lbl_8038A048[];
extern const F32 lbl_8038A04C[];
Cell* fn_80308024(void*, int, int);
void fn_8020E6CC(char*, char*);
}
extern "C" void fn_802E14FC(char* o, float a, float f2)
{
    float g = *(F32*)(o + 0x9c);
    float r = a / g;
    *(S32*)(o + 0x374) = 1;
    float k = r * r;
    int y = 0;
    while (y < *(S32*)(o + 0x98)) {
        int x = 0;
        int ny = y + 1;
        while (x < *(S32*)(o + 0x94)) {
            Cell* c = fn_80308024(o, x, y);
            if (!(c->fl & 1))
                c->f = k;
            x++;
        }
        y = ny;
    }
    float t;
    if (f2 >= lbl_8038A048[0]) {
        t = f2;
        if (!(f2 <= lbl_8038A04C[0]))
            t = lbl_8038A04C[0];
    } else
        t = lbl_8038A048[0];
    *(F32*)(o + 0x378) = lbl_8038A04C[0] - t;
    if (*(GP(char)*)(o + 0x8c))
        fn_8020E6CC(*(GP(char)*)(o + 0x8c) + 0x10, o + 0x4c);
}
