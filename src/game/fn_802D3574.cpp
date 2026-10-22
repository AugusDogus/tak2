#include "port/types.h"
#include "game/vtab.h"
struct O {
    char pad[0x78];
    F32 c[4][8];
    char pad2[0x198 - 0x78 - 0x80];
    VS8(a) VS8(b) VS8(c1) VS8(d) VS7(e) virtual void Set(int i, float a, float b, float c, float d);
};
extern "C" float lbl_80385394[];
extern "C" float lbl_80385398[];
extern "C" void fn_802D3574(O* o, float a, float b, float c, float d) {
    float lo = lbl_80385394[0];
    for (int i = 0; i < 4; i++) {
        float r = o->c[i][0] + a;
        float g = o->c[i][1] + b;
        float bb = o->c[i][2] + c;
        float aa = o->c[i][3] + d;
        if (r < lo) r = lo;
        if (r > lbl_80385398[0]) r = lbl_80385398[0];
        if (g < lo) g = lo;
        if (g > lbl_80385398[0]) g = lbl_80385398[0];
        if (bb < lo) bb = lo;
        if (bb > lbl_80385398[0]) bb = lbl_80385398[0];
        if (aa < lo) aa = lo;
        if (aa > lbl_80385398[0]) aa = lbl_80385398[0];
        o->Set(i, r, g, bb, aa);
    }
}
