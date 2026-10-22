#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x50=0,0x80405B70=0,0x80405B74=0
// ppcdiff-run: PPC_POKE=a1+0x50=0,0x80405B70=1,0x80405B74=1
// ppcdiff-run: PPC_POKE=a1+0x50=0,0x80405B70=1,0x80405B74=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8034BDBC[];      // 0.0
extern const F32 lbl_8034BDC0[];      // 1.0
extern const F32 lbl_8034BDC4[];      // 0.05
extern const F32 lbl_8034BDC8[];      // 0.95
extern S32 lbl_80404E78;
extern Vec3f lbl_803BF144[4];           // bottom bar corners (guarded function-local static of the original, guard lbl_80405B70)
extern Vec3f lbl_803BF174[4];           // top bar corners (guard lbl_80405B74)
extern S32 lbl_80405B70, lbl_80405B74;
void* fn_8029F2E4(int, int, int, int, Vec3f*, void*, S32*, int);   // screen quad
}

// Create the two letterbox bars (bottom and top 5% of the screen) if not created yet. The
// original's corner tables are guarded function-local statics (lbl_803BF144, lbl_803BF174), used here at their own
// addresses: the quads keep pointers to them.
extern "C" void fn_8003B8E8(char* p) {
    if (F(void*, p, 0x50)) return;
    Vec3f* bottom = lbl_803BF144;
    if (!lbl_80405B70) {
        lbl_80405B70 = 1;
        bottom[0] = Vec3f(lbl_8034BDBC[0], lbl_8034BDBC[0], lbl_8034BDBC[0]);
        bottom[1] = Vec3f(lbl_8034BDC0[0], lbl_8034BDBC[0], lbl_8034BDBC[0]);
        bottom[2] = Vec3f(lbl_8034BDC0[0], lbl_8034BDC4[0], lbl_8034BDBC[0]);
        bottom[3] = Vec3f(lbl_8034BDBC[0], lbl_8034BDC4[0], lbl_8034BDBC[0]);
    }
    Vec3f* top = lbl_803BF174;
    if (!lbl_80405B74) {
        lbl_80405B74 = 1;
        top[0] = Vec3f(lbl_8034BDBC[0], lbl_8034BDC8[0], lbl_8034BDBC[0]);
        top[1] = Vec3f(lbl_8034BDC0[0], lbl_8034BDC8[0], lbl_8034BDBC[0]);
        top[2] = Vec3f(lbl_8034BDC0[0], lbl_8034BDC0[0], lbl_8034BDBC[0]);
        top[3] = Vec3f(lbl_8034BDBC[0], lbl_8034BDC0[0], lbl_8034BDBC[0]);
    }
    F(void*, p, 0x50) = fn_8029F2E4(0x12345678, 0, 0xffff, 0x20, bottom, 0, &lbl_80404E78, -1);
    F(void*, p, 0x54) = fn_8029F2E4(0x12345678, 0, 0xffff, 0x20, top, 0, &lbl_80404E78, -1);
}
