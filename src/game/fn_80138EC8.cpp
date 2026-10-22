// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92002824=0,0x92002818=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92002824=0,0x92002818=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=3,0x92002824=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92002824=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=0,0x92002824=0,0x92002818=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=0,0x92002824=0,0x92002818=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803619A0[];              // sound name
void fn_8011507C(char*, int, int);       // store the step
void fn_8013C2A4(char*, int);
void fn_801C0BD0(char*, char*, char*, float, float);   // sound on an object
}
// Jump start of the player state (s; owner at +0), refused (step 0) in owner states above 2 or on a surface
// (+0x2824): the jump time comes from +0x295c, the up speed from +0x28e8, the swing timer starts; for the first
// two jumps (+0x2818 <= 1) the config's (+0x128) hang time +0x3c is taken and its launch vector (0, +0x34, +0x38)
// is turned by the owner's matrix (+0x40): the vertical part replaces the up speed, the horizontal part is added
// to the velocity (+0x64). Then the state is reset, the pending pair set, step 1 stored and the jump sound played.
extern "C" void fn_80138EC8(char* s)
{
    char* own = F(GP(char), s, 0);
    if (F(S32, own, 0x210) > 2 || F(S32, s, 0x2824) != 0) {
        fn_8011507C(F(GP(char), s, 0), 0, 0);
        return;
    }
    F(F32, s, 0x2800) = F(F32, s, 0x295c);
    F(F32, own, 0x68) = F(F32, s, 0x28e8);
    F(S32, s, 0x2810) = 1;
    if (F(S32, s, 0x2818) <= 1) {
        char* cfg = F(GP(char), s, 0x128);
        F(F32, s, 0x2814) = F(F32, cfg, 0x3c);
        own = F(GP(char), s, 0);
        F32* m = (F32*)(own + 0x40);
        volatile float zero = 0.0f;              // the original multiplies and adds a stored 0
        float vx = zero, vy = F(F32, cfg, 0x34), vz = F(F32, cfg, 0x38);
        float rx = vz * m[6] + (vx * m[0] + vy * m[3]);
        float ry = vz * m[7] + (vx * m[1] + vy * m[4]);
        float rz = vz * m[8] + (vx * m[2] + vy * m[5]);
        F(F32, own, 0x68) = ry;
        own = F(GP(char), s, 0);
        float nx = F(F32, own, 0x64) + rx;
        float ny = F(F32, own, 0x68) + zero;
        float nz = F(F32, own, 0x6c) + rz;
        F(F32, own, 0x64) = nx;
        F(F32, own, 0x6c) = nz;
        F(F32, own, 0x68) = ny;
    }
    fn_8013C2A4(s, 0);
    F(S32, s, 0x28cc) = 1;
    F(F32, s, 0x2830) = 0.0f;
    F(S32, s, 0x28c8) = 1;
    fn_8011507C(F(GP(char), s, 0), 1, 0);
    fn_801C0BD0(lbl_803619A0, F(GP(char), s, 0), 0, 1.0f, 0.0f);
}
