#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x918=0x4a000000,a1+0x91c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x918=0,a1+0x91c=0x4a000000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const F32 lbl_803D527C[];       // game time
extern char lbl_8035CD68[];        // bone name ("pelvis")
extern char lbl_8035C768[];        // effect/actor name
void fn_800B65C8(char*, int);
void fn_800B6808(char*, int);
void fn_8023B8C8(char*, int, int, int, int);
int fn_8023B99C(char*, const char*);
Vec3f fn_8023BE98(char*, int);
Vec3f fn_8023BE1C(char*, int, const Vec3f&);
char* fn_80293088(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);
void fn_80294BF0(char*);
}

// State machine of a thrown item (p+0x934: 0 launch, 1 fly, 5 finished).
extern "C" void fn_800CF808(char* p) {
    if (F(float, p, 0x918) > 1000000.0f) {
        fn_800B65C8(p, 5);
        return;
    }
    switch (F(int, p, 0x934)) {
    case 0: {
        F(float, p, 0x948) = lbl_803D527C[0] + 0.25f;
        fn_8023B8C8(p, 0x300, 1, 0, 0);
        if (F(char*, p, 0x8dc)) fn_80294BF0(F(char*, p, 0x8dc));
        int bone = fn_8023B99C(p, lbl_8035CD68);
        F(Vec3f, p, 0x954) = fn_8023BE98(p, bone);
        Vec3f d(0.0f, 2.0f, 1.0f);
        d = d * F(Mtx33, p, 0x40);
        F(char*, p, 0x8dc) = fn_80293088(lbl_8035C768, &F(Vec3f, p, 0x954), 0, &d, 0, 0, 0, 0, -1);
        d = F(Vec3f, p, 0x34) - F(Vec3f, p, 0x90c);
        Vec3f* pd = &d;
        pd->y = pd->y + 1.0f;
        d.Normalize();
        d *= 9.0f;
        F(Vec3f, p, 0x64) = d;
        F(float, p, 0x534) = -2.0f;
        fn_800B6808(p, 1);
        break;
    }
    case 1: {
        Vec3f d(0.0f, 0.0f, 0.1f);
        d = d * F(Mtx33, p, 0x40);
        int bone = fn_8023B99C(p, lbl_8035CD68);
        F(Vec3f, p, 0x954) = fn_8023BE1C(p, bone, d);
        float t = F(float, p, 0x830);
        if (!(t > 0.0f)) {
            fn_800B6808(p, 5);
        } else if (lbl_803D527C[0] > F(float, p, 0x948)) {
            t = t - 0.1f;
            F(float, p, 0x830) = t;
            F(float, p, 0x948) = lbl_803D527C[0] + 0.5f;
            if (!(t > 0.0f)) fn_800B6808(p, 5);
        }
        break;
    }
    case 5:
        if (F(char*, p, 0x8dc)) {
            fn_80294BF0(F(char*, p, 0x8dc));
            F(int, p, 0x8dc) = 0;
        }
        fn_800B65C8(p, 5);
        break;
    default:
        break;
    }
}
