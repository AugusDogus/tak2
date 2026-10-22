#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x74=0
// ppcdiff-run: PPC_POKE=a1+0x74=1
// ppcdiff-run: PPC_POKE=a1+0x74=2
// ppcdiff-run: PPC_POKE=a1+0x74=3
// ppcdiff-run: PPC_POKE=a1+0x74=4
// ppcdiff-run: PPC_POKE=a1+0x74=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Prov { char pad[0x14]; VS1(a) virtual Vec3f At1(float); virtual Vec3f At2(float); };
struct Obj {
    char pad[0xa0];
    VS7(a) virtual void Fin();
    VS8(b) VS3(c) virtual void S19(float);
    virtual void S20(float);
    virtual void S21(float);
};
extern "C" {
extern const F32 lbl_8037D0D8[], lbl_8037D0DC[];
float fn_8026BB1C(void*);
int fn_8026BB24(void*);
Vec3f fn_8026CE50(void*, float);
Vec3f fn_8026CF70(void*, float);
}
static inline Vec3f Neg(const Vec3f& w) { return Vec3f(-w.x, -w.y, -w.z); }
extern "C" int fn_801FE1C4(char* o, float dt)
{
    int st = F(int, o, 0x74);
    Obj* ob = (Obj*)o;
    if (st == 2) {
        ob->S20(dt);
        F(float, o, 0x1c) = F(float, o, 0x2c) * dt + F(float, o, 0x1c);
        if (F(float, o, 0x2c) == lbl_8037D0D8[0])
            F(int, o, 0x74) = 3;
    } else if (st == 0) {
        F(float, o, 0x70) = F(float, o, 0x70) + dt;
        if (F(float, o, 0x70) > lbl_8037D0D8[0])
            F(int, o, 0x74) = 1;
    } else if (st == 1) {
        ob->S19(dt);
        F(float, o, 0x1c) = F(float, o, 0x2c) * dt + F(float, o, 0x1c);
        float lim = fn_8026BB1C(F(void*, o, 4)) - lbl_8037D0DC[0];
        if (F(float, o, 0x1c) > lim) {
            if (fn_8026BB24(F(void*, o, 4))) {
                F(int, o, 0x78) = st;
                F(float, o, 0x1c) = F(float, o, 0x1c) - fn_8026BB1C(F(void*, o, 4));
            } else
                F(int, o, 0x74) = 2;
        }
    } else if (st == 3) {
        ob->S21(dt);
        F(float, o, 0x1c) = F(float, o, 0x2c) * dt + F(float, o, 0x1c);
        if (F(float, o, 0x1c) < lbl_8037D0DC[0])      // cror un,eq,gt + bso: state 4 when the value is BELOW the threshold
            F(int, o, 0x74) = 4;
    } else if (st == 4) {
        ob->S20(dt);
        F(float, o, 0x1c) = F(float, o, 0x2c) * dt + F(float, o, 0x1c);
        if (F(float, o, 0x2c) == lbl_8037D0D8[0])
            F(int, o, 0x74) = 1;
    }
    if (F(int, o, 0x8c) != 0) {
        F(Vec3f, o, 0x44) = fn_8026CE50(F(void*, o, 4), F(float, o, 0x1c));
        if (F(float, o, 0x2c) < lbl_8037D0D8[0]) {
            F(Vec3f, o, 0x38) = Neg(fn_8026CF70(F(void*, o, 4), F(float, o, 0x1c)));
        } else
            F(Vec3f, o, 0x38) = fn_8026CF70(F(void*, o, 4), F(float, o, 0x1c));
    } else {
        Prov* p = F(Prov*, o, 4);
        F(Vec3f, o, 0x44) = p->At1(F(float, o, 0x1c));
        if (F(float, o, 0x2c) < lbl_8037D0D8[0]) {
            F(Vec3f, o, 0x38) = Neg(F(Prov*, o, 4)->At2(F(float, o, 0x1c)));
        } else
            F(Vec3f, o, 0x38) = F(Prov*, o, 4)->At2(F(float, o, 0x1c));
    }
    ob->Fin();
    return 1;
}
