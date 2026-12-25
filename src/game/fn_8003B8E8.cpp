#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x50=0,0x80405B70=0,0x80405B74=0
// ppcdiff-run: PPC_POKE=a1+0x50=0,0x80405B70=1,0x80405B74=1
// ppcdiff-run: PPC_POKE=a1+0x50=0,0x80405B70=1,0x80405B74=0
#include "math/vec.h"
struct Quad;
struct Letterbox {
    char pad0[0x50];
    GP(Quad) bottom;   // 0x50
    GP(Quad) top;      // 0x54
};
extern "C" {
extern S32 lbl_80404E78;
extern Vec3f lbl_803BF144[4];            // bottom bar corners
extern Vec3f lbl_803BF174[4];            // top bar corners
extern S32 lbl_80405B70, lbl_80405B74;   // guards of the function-level statics
Quad* fn_8029F2E4(int id, int, int, int, Vec3f* corners, void*, S32* color, int);   // screen quad
}

// Create the two letterbox bars (bottom and top 5% of the screen) if not created yet.
extern "C" void fn_8003B8E8(Letterbox* p) {
    if (p->bottom) return;
    // function-level statics; fn_8029F2E4 keeps pointers to them, so the host build fills the guest copies
#ifndef TAK2_HOST
    static Vec3f bottom[4] = {
        Vec3f(0.0f, 0.0f, 0.0f), Vec3f(1.0f, 0.0f, 0.0f), Vec3f(1.0f, 0.05f, 0.0f), Vec3f(0.0f, 0.05f, 0.0f),
    };
    static Vec3f top[4] = {
        Vec3f(0.0f, 0.95f, 0.0f), Vec3f(1.0f, 0.95f, 0.0f), Vec3f(1.0f, 1.0f, 0.0f), Vec3f(0.0f, 1.0f, 0.0f),
    };
#else
    Vec3f* bottom = lbl_803BF144;
    Vec3f* top = lbl_803BF174;
    if (!lbl_80405B70) {
        bottom[0].Set(0.0f, 0.0f, 0.0f);
        bottom[1].Set(1.0f, 0.0f, 0.0f);
        bottom[2].Set(1.0f, 0.05f, 0.0f);
        bottom[3].Set(0.0f, 0.05f, 0.0f);
        lbl_80405B70 = 1;
    }
    if (!lbl_80405B74) {
        top[0].Set(0.0f, 0.95f, 0.0f);
        top[1].Set(1.0f, 0.95f, 0.0f);
        top[2].Set(1.0f, 1.0f, 0.0f);
        top[3].Set(0.0f, 1.0f, 0.0f);
        lbl_80405B74 = 1;
    }
#endif
    p->bottom = fn_8029F2E4(0x12345678, 0, 0xffff, 0x20, bottom, 0, &lbl_80404E78, -1);
    p->top = fn_8029F2E4(0x12345678, 0, 0xffff, 0x20, top, 0, &lbl_80404E78, -1);
}
