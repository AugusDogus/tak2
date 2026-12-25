#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5E7C[], kClass_Mover[], kClass_Avatar[];
extern F32 lbl_80406F88;              // pi / 180
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_80405708;
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);
float sinf(float);               // sinf
float cosf(float);               // cosf
float fn_801CDF4C(S32*);                // random 0..1
void fn_8008D7F0(char*, void*);
int fn_801E4E28(char*, Vec3f*, float);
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
extern "C" void SwingingBlock__RammedActor(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float dx = ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    float dz = ts_PopFloat(a, b);
    char* self = F(char*, a, 0xc8);
    if (IsA(o, lbl_803C5E7C)) {
        fn_8008D7F0(o, self + 0x64);
        return;
    }
    if (!IsA(o, kClass_Mover) && !IsA(o, kClass_Avatar)) return;
    Vec3f d(dx, 0.0f, dz);
    Vec3f* ang = Ang(self);
    d.Normalize();
    d *= 5.0f;
    d += F(Vec3f, o, 0x34);
    if (IsA(o, kClass_Mover)) {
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
    d.Set(sinf(h), 0.0f, cosf(h));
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
