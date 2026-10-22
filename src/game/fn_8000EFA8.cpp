#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;              // degrees -> radians
extern Vec3f lbl_803BEC24[4];          // corner offsets
extern S32 lbl_80405B54;                // their init guard
char* fn_802AB73C(void*, void*, S32*);
float fn_802AB6B8(void*, void*);
char* fn_801D5A28(const char*);         // object by name
float fn_8018D424(float);               // sinf
void fn_80205680(void*, float);         // set yaw
void fn_80200884(void*, Vec3f*);
}

static inline float Deg(float d) { return lbl_80406F88 * d; }

static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }
static inline Mtx33& Rot(char* o) { return F(Mtx33, o, 0x40); }

// Script: sway the caller's yaw by 5 degrees * sin(arg4 / 2), then move the four objects named
// by args 0-3 to the caller's corner points (+-1.8, 0, +-1) in its local frame.
extern "C" void fn_8000EFA8(char* a, void* b) {
    int own[4];
    char* names[4];
    names[0] = fn_802AB73C(a, b, &own[0]);
    names[1] = fn_802AB73C(a, b, &own[1]);
    names[2] = fn_802AB73C(a, b, &own[2]);
    names[3] = fn_802AB73C(a, b, &own[3]);
    float t = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    fn_80205680(self, fn_8018D424(t * 0.5f) * Deg(5.0f));
    int i;
    for (i = 0; i < 4; i++) {
        char* o = fn_801D5A28(names[i]);
        if (o) {
            // the original's guarded function-local static, at its own address (other code may read it)
            if (!lbl_80405B54) {
                lbl_80405B54 = 1;
                lbl_803BEC24[0] = Vec3f(1.8f, 0.0f, -1.0f); lbl_803BEC24[1] = Vec3f(1.8f, 0.0f, 1.0f);
                lbl_803BEC24[2] = Vec3f(-1.8f, 0.0f, -1.0f); lbl_803BEC24[3] = Vec3f(-1.8f, 0.0f, 1.0f);
            }
            Vec3f p = Pos(self) + lbl_803BEC24[i] * Rot(self);
            fn_80200884(o, &p);
        }
    }
    for (i = 0; i < 4; i++) {
        if (own[i] && names[i]) delete[] names[i];
    }
}
// ppcdiff-run: PPC_RETSEQ=fn_801D5A28=0x92600000/0/0x92610000/0,fn_802AB73C=0x92700000/0x92700000/0/0x92700000 PPC_AFTER=fn_802AB73C#1:a3+0=1;fn_802AB73C#2:a3+0=0;fn_802AB73C#3:a3+0=1;fn_802AB73C#4:a3+0=1 PPC_RETF=fn_802AB6B8=1.0 PPC_POKE=a1+0xc8=0x92500000
// ppcdiff-run: PPC_RETSEQ=fn_801D5A28=0/0x92600000/0/0x92610000 PPC_AFTER=fn_802AB73C#1:a3+0=0;fn_802AB73C#2:a3+0=1;fn_802AB73C#3:a3+0=0;fn_802AB73C#4:a3+0=0 PPC_RET=fn_802AB73C=0x92700000 PPC_RETF=fn_802AB6B8=2.0 PPC_POKE=a1+0xc8=0x92500000
// ppcdiff-run: PPC_RET=fn_801D5A28=0x92600000,fn_801D5A28=0x92600000,fn_802AB73C=0x92700000 PPC_AFTER=fn_802AB73C:a3+0=1 PPC_POKE=a1+0xc8=0x92500000
