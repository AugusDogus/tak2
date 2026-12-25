#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5E7C[], lbl_803C5D4C[], lbl_803C5D5C[];
extern F32 lbl_80406F88;              // pi / 180
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_80405708;
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
float fn_801CDF4C(S32*);                // random 0..1
void fn_8008D7F0(char*, void*);
void fn_801E4E28(char*, Vec3f*, float);
void fn_8010F39C(char*, Vec3f*, float);
int fn_8013D230(void*);
}
struct Mount {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual char* Rider();   // +0x30
};
static inline Vec3f* Ang(char* s) { return &F(Vec3f, s, 0x2a0); }
struct Obj { char pad[0x40c]; GP(void) parts[4]; };
static inline int IsA(char* o, TypeId* t) { return (F(unsigned, o, 0) & t->mask) == t->value; }

// Script (object, dx, -, dz): knock the object back along (dx, 0, dz). Type 5E7C objects get
// fn_8008D7F0 instead. A mounted object (+0x6364) that is knocked off also throws its rider to a
// point 3.75 away at a random +-30 degrees from the caller's heading.
extern "C" void fn_80025F5C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float dx = fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    float dz = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    if (IsA(o, lbl_803C5E7C)) {
        fn_8008D7F0(o, self + 0x64);
        return;
    }
    if (!IsA(o, lbl_803C5D4C) && !IsA(o, lbl_803C5D5C)) return;
    Vec3f d(dx, 0.0f, dz);
    Vec3f* ang = Ang(self);
    d.Normalize();
    d *= 5.0f;
    d += F(Vec3f, o, 0x34);
    if (IsA(o, lbl_803C5D4C)) {
        fn_801E4E28(o, &d, 5.0f);
        F(int, o, 0x538) = 0;
        return;
    }
    fn_8010F39C(o, &d, 3.0f);
    if (fn_8013D230(((Obj*)o)->parts[F(int, o, 0x32c)]) != 1) return;
    if (!F(char*, o, 0x6364)) return;
    ang = Ang(self);
    float h = ang->y;
    if (fn_801CDF4C(&lbl_80405F88) < 0.5f) h -= lbl_80406F88 * 30.0f;
    else h += lbl_80406F88 * 30.0f;
    d.Set(fn_8018D424(h), 0.0f, fn_8018D25C(h));
    d *= 3.75f;
    d += F(Vec3f, o, 0x34);
    char* r = F(char*, o, 0x6364);
    Mount* m = F(Mount*, o, 0x98);
    F(Mount*, r, 0x374) = m;
    if (m) {
        F(char*, r, 0x28) = m->Rider();
        char* x = F(Mount*, r, 0x374)->Rider();
        int fl = lbl_80405708;
        F(char*, r, 0x378) = x;
        if (fl) F(int, x, 0x10c) |= fl;
    } else {
        F(Mount*, r, 0x28) = 0;
        F(Mount*, r, 0x378) = 0;
    }
    fn_801E4E28(F(char*, o, 0x6364), &d, 8.0f);
    F(int, F(char*, o, 0x6364), 0x538) = 0;
}
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x1055
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x2055 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_8013D230=1 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x3055,0x92606364=0x92700000,0x80405708=0x40 PPC_RETF=fn_801CDF4C=0.2
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_8013D230=1 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x3055,0x92606364=0x92700000,0x92600098=0,0x80405708=0 PPC_RETF=fn_801CDF4C=0.8
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_8013D230=1 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x3055,0x92606364=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_8013D230=0 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x3055
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5E7C=0x1000,0x803C5E80=0xff00,0x803C5D4C=0x2000,0x803C5D50=0xff00,0x803C5D5C=0x3000,0x803C5D60=0xff00,0x9260032c=1,0x92600098=0x92710000,0x92600000=0x4055
