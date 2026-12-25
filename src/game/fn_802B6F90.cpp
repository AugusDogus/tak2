#include "port/types.h"
struct O {
    char pad[0xc];
    F32 fc;
    char pad2[0x68 - 0x10];
    S32 i68;
    F32 f6c, f70, f74, f78;
    S32 i7c, i80, i84, i88;
};
extern "C" int gScreenWidth[];
extern "C" float fn_802B40FC(O*);
extern "C" void View__SetViewportRect(O* o, float a, float b, float c, float d) {
    o->f74 = c;
    o->f6c = a;
    o->f70 = b;
    o->f78 = d;
    o->i80 = (int)((float)gScreenWidth[0] * c);
    o->i84 = (int)((float)gScreenWidth[1] * d);
    float r = fn_802B40FC(o);
    o->i68 = 1;
    o->i7c = 1;
    o->i88 = 1;
    o->fc = r * (c / d);
}
