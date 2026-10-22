// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_8035C818[];              // sound name
extern char lbl_80354894[];              // effect name
void fn_800B6808(char*, int);            // set action
void fn_800D0928(char*);
float fn_8018CF54(float);                // sqrt
void fn_801C0BFC(char*, Vec3f*, int);    // in a2=3   sound at position
void fn_8023AF58(void*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // in a2=3
}
// Twin of fn_800C7568 with an upward hop.
// Phase step of a creature's knock-back (not while busy). Phase 0: a 3 s timer (+0x890), the velocity becomes the
// unit direction away from the point +0x90c with the vertical part set to 6 (a hop), animation 0x700, action 1, busy since now. Phase 1: the
// animation is frozen (fn_8023AF58 with 0), fn_800D0928 runs, and a sound and an effect are made at the position.
extern "C" void fn_800C730C(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        F(F32, s, 0x890) = lbl_803D527C[0] + 3.0f;
        float dx = F(F32, s, 0x34) - F(F32, s, 0x90c);
        float dy = F(F32, s, 0x38) - F(F32, s, 0x910);
        float dz = F(F32, s, 0x3c) - F(F32, s, 0x914);
        float inv = 1.0f / fn_8018CF54(dx * dx + dy * dy + dz * dz);
        F(F32, s, 0x64) = dx * inv;
        F(F32, s, 0x6c) = dz * inv;
        F(F32, s, 0x68) = 6.0f;
        fn_8023B8C8(s, 0x700, 1, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    }
    case 1:
        fn_8023AF58(s, 0.0f);
        fn_800D0928(s);
        fn_801C0BFC(lbl_8035C818, (Vec3f*)(s + 0x34), 0);
        fn_8028D774(lbl_80354894, (Vec3f*)(s + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    }
}
