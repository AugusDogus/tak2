#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x11,0x80405B50=0 PPC_RET=fn_802DD678=1 PPC_AFTER=fn_802DD678:a3+0=0x92600000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x11,0x80405B50=1 PPC_RET=fn_802DD678=1,fn_80190C20=0 PPC_AFTER=fn_802DD678:a3+0=0x92600000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x11,0x80405B50=1 PPC_RET=fn_802DD678=0,fn_802FC184=3,fn_802FC418=0x92610000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x11,0x80405B50=1 PPC_RET=fn_802DD678=0,fn_802FC184=0xffffffff
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x10
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern S32 lbl_80405B50;            // static init guard
extern Vec3f lbl_803BEC18[];        // static probe half-extent
extern float lbl_80345A5C[], lbl_80345A60[];
extern char lbl_80345A50[];         // material name
extern GP(void) lbl_80405948;
extern GP(void) lbl_804060DC;
char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
struct Segment;
struct WorldHit { char pad[0x18]; GP(char) surface; };
int fn_802DD678(void*, Segment*, WorldHit*, int);
int fn_802FC184(void*, Segment*, Vec3f*, Vec3f*);
char* fn_802FC418(void*, int);
int fn_80190C20(const char*, const char*);   // strcmp
}
struct Segment { Vec3f a, b; Segment(const Vec3f& x, const Vec3f& y) : a(x), b(y) {} };

// Script: 0 if object arg0 stands on the named material (only on level type 0x11), else 1.
extern "C" void fn_8000B7BC(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    int r = 1;
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 0x4) == 0x11) {
        if (!lbl_80405B50) {
            lbl_803BEC18[0].Set(lbl_80345A5C[0], lbl_80345A60[0], lbl_80345A5C[0]);
            lbl_80405B50 = 1;
        }
        Segment s(F(Vec3f, o, 0x34) - lbl_803BEC18[0], F(Vec3f, o, 0x34) + lbl_803BEC18[0]);
        char* mat = 0;
        WorldHit wh;
        Vec3f hit;
        if (fn_802DD678(lbl_80405948, &s, &wh, 0)) {
            mat = F(char*, wh.surface, 0xcc) + 0x20;
        } else {
            int id = fn_802FC184(lbl_804060DC, &s, &hit, &hit);
            if (id != -1) mat = F(char*, fn_802FC418(lbl_804060DC, id), 0x2cc);
        }
        if (mat && F(int, F(char*, lbl_80404F64, 0x3a0), 0x4) == 0x11 && !fn_80190C20(mat, lbl_80345A50)) r = 0;
    }
    fn_802AB564(a, b, r);
}
