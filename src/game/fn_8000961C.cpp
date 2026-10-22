#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=0x92500000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/0 PPC_POKE=0x803C5E7C=1,0x803C5E80=0,0x803C5D4C=0,0x803C5D50=0,0x803C5D5C=0,0x803C5D60=0,0x803C5E5C=1,0x803C5E60=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/1 PPC_POKE=0x803C5E7C=1,0x803C5E80=0,0x803C5D4C=0,0x803C5D50=0,0x803C5D5C=0,0x803C5D60=0,0x803C5E5C=1,0x803C5E60=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/1 PPC_POKE=0x803C5E7C=1,0x803C5E80=0,0x803C5D4C=0,0x803C5D50=0,0x803C5D5C=0,0x803C5D60=0,0x803C5E5C=1,0x803C5E60=0,0x803C5D4C=1,0x9250032c=0xb,0x92500210=1,0x92506364=0x92520000 PPC_RET=fn_8013D230=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/1 PPC_POKE=0x803C5E7C=1,0x803C5E80=0,0x803C5D4C=0,0x803C5D50=0,0x803C5D5C=0,0x803C5D60=0,0x803C5E5C=1,0x803C5E60=0,0x803C5D4C=1,0x9250032c=0xb,0x92500210=5,0x92506364=0 PPC_RET=fn_8013D230=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/1 PPC_POKE=0x803C5E7C=1,0x803C5E80=0,0x803C5D4C=0,0x803C5D50=0,0x803C5D5C=0,0x803C5D60=0,0x803C5E5C=1,0x803C5E60=0,0x803C5D4C=1,0x9250032c=3
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/1 PPC_POKE=0x803C5E7C=1,0x803C5E80=0,0x803C5D4C=0,0x803C5D50=0,0x803C5D5C=0,0x803C5D60=0,0x803C5E5C=1,0x803C5E60=0,0x803C5D4C=1,0x803C5D5C=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5E7C[], lbl_803C5D4C[], lbl_803C5D5C[], lbl_803C5E5C[];
extern S32 lbl_80405F88;              // random seed
extern U32 lbl_80405708;
extern F32 lbl_80406F88;            // degrees -> radians
extern char lbl_803D5340[];           // message dispatcher
char* fn_802AB650(void*, void*);
void fn_8008D7F0(void*, void*);
float fn_801CDF4C(S32*);              // random [0, 1)
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_801E4E28(void*, Vec3f*, float);
void fn_80115880(void*, float);
void fn_8010F39C(void*, Vec3f*, float);
int fn_8013D230(void*);
void fn_801CA81C(void*, int, int, void*, void*);
}
static inline int IsA(char* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct Mount {
    virtual void Rider_pad0();
    virtual void Rider_pad1();
    virtual void Rider_pad2();
    virtual void Rider_pad3();
    virtual void Rider_pad4();
    virtual char* Rider();
};

// Heading 30 degrees to a random side of `ang` (or exactly `ang` when `exact`).
static inline void Veer(float& ang) {
    if (fn_801CDF4C(&lbl_80405F88) < 0.5f) ang -= lbl_80406F88 * 30.0f;
    else ang = lbl_80406F88 * 30.0f + ang;
}
struct ObjStates { char pad[0x40c]; GP(void) states[1]; };

// Script: knock object arg0 away from the caller (arg1: keep exact heading).
extern "C" void fn_8000961C(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    int exact = fn_802AB650(a, b) != 0;
    char* self = F(char*, a, 0xc8);
    if (IsA(o, lbl_803C5E7C)) {
        fn_8008D7F0(o, self + 0x64);
        return;
    }
    if (!IsA(o, lbl_803C5D4C) && !IsA(o, lbl_803C5D5C)) return;
    if (IsA(o, lbl_803C5E5C)) return;
    char* move = self + 0x2a0;
    float ang = F(float, move, 0x4);
    if (!exact) Veer(ang);
    Vec3f v(fn_8018D424(ang), 0.0f, fn_8018D25C(ang));
    v *= 5.0f;
    v += F(Vec3f, o, 0x34);
    if (IsA(o, lbl_803C5D4C)) {
        fn_801E4E28(o, &v, 5.0f);
        F(int, o, 0x538) = 0;
    } else {
        if (F(int, o, 0x32c) != 0xb) return;
        fn_80115880(o, -0.4f);
        if (F(int, o, 0x210) <= 2) fn_8010F39C(o, &v, 3.0f);
        if (fn_8013D230(((ObjStates*)o)->states[F(int, o, 0x32c)]) == 1 && F(char*, o, 0x6364)) {
            // also throw the rider
            ang = F(float, move, 0x4);
            Veer(ang);
            v.Set(fn_8018D424(ang), 0.0f, fn_8018D25C(ang));
            v *= 3.75f;
            v += F(Vec3f, o, 0x34);
            fn_801CA81C(lbl_803D5340, 0x300c8, 0, self, F(char*, o, 0x6364));
            char* rider = F(char*, o, 0x6364);
            Mount* m = F(Mount*, o, 0x98);
            F(Mount*, rider, 0x374) = m;
            if (m) {
                F(char*, rider, 0x28) = m->Rider();
                char* r = F(Mount*, rider, 0x374)->Rider();
                unsigned fl = lbl_80405708;
                F(char*, rider, 0x378) = r;
                if (fl) F(unsigned, r, 0x10c) |= fl;
            } else {
                F(char*, rider, 0x28) = 0;
                F(char*, rider, 0x378) = 0;
            }
            fn_801E4E28(F(char*, o, 0x6364), &v, 8.0f);
            F(int, F(char*, o, 0x6364), 0x538) = 0;
        }
    }
    fn_801CA81C(lbl_803D5340, 0x300c8, 0, self, o);
}
