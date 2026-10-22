#include "port/types.h"
#include "game/vtab.h"
struct W {
    char pad[0x198];
    VS8(f0)
    VS7(f1)
    virtual void S15(float, float);
    VS5(f2)
    virtual void S21(float, float);
    VS5(f3)
    virtual void S27(float, float);
    VS3(f4)
    virtual void S31(float, float, float, float);
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS8(f13)
    VS2(f14)
    virtual void S106(float, float, float, float);
    virtual void S107(float, float, float);
    virtual void S108(int, int, int, int);
    VS2(f15)
    virtual void S111(float, float, float, float);
    virtual void S112(float, float);
    virtual void S113(int, int, int, int);
};
extern "C" {
extern F32 lbl_803852A8[];
extern F32 lbl_803852AC[];
extern F32 lbl_803852B0[];
extern F32 lbl_803852B4[];
extern F32 lbl_803852B8[];
extern F32 lbl_803852BC[];
extern F32 lbl_803852C0[];
extern F32 lbl_803852C4[];
extern F32 lbl_803852C8[];
extern F32 lbl_803852CC[];
void fn_802CD75C(W*);
void fn_802D6DF4(char*);
void fn_802D32EC(float, float, float, float, char*);
}
extern "C" void fn_802D0550(W* o) {
    fn_802CD75C(o);
    fn_802D6DF4((char*)o + 0x5c80);
    o->S15(lbl_803852A8[0], lbl_803852AC[0]);
    o->S27(lbl_803852B0[0], lbl_803852B0[0]);
    o->S21(lbl_803852B0[0], lbl_803852B0[0]);
    o->S31(lbl_803852B4[0], lbl_803852B4[0], lbl_803852B8[0], lbl_803852BC[0]);
    fn_802D32EC(lbl_803852C0[0], lbl_803852C0[0], lbl_803852C4[0], lbl_803852C0[0], (char*)o + 0x2f10);
    o->S106(lbl_803852C0[0], lbl_803852C0[0], lbl_803852C4[0], lbl_803852C0[0]);
    o->S107(lbl_803852C8[0], lbl_803852B4[0], lbl_803852B0[0]);
    o->S108(1, 0xff, 2, 2);
    o->S111(lbl_803852C0[0], lbl_803852C0[0], lbl_803852C4[0], lbl_803852C0[0]);
    o->S112(lbl_803852CC[0], lbl_803852B4[0]);
    o->S113(0, 0xff, 2, 2);
}
