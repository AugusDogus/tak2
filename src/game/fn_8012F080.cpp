// ppcdiff-run: --sane PPC_RET=fn_802ABEEC=0x7100
// ppcdiff-run: --sane PPC_RET=fn_802ABEEC=0x100,fn_8011A730=1 PPC_RETF=fn_80182684=700.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1
// ppcdiff-run: --sane PPC_RET=fn_802ABEEC=0x100,fn_8011A730=1 PPC_RETF=fn_80182684=700.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_RET=fn_802ABEEC=0x100,fn_8011A730=1 PPC_RETF=fn_80182684=500.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1
// ppcdiff-run: --sane PPC_RET=fn_802ABEEC=0x100,fn_8011A730=0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1
// ppcdiff-run: --sane PPC_RET=fn_802ABEEC=0x100 PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern char lbl_8034B96C[];              // bone name
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_801194EC(char*, Vec3f*, Vec3f*);            // in a2=3 a3=3
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
float fn_80182684(char*, int);
int fn_8023B99C(char*, const char*);     // bone index
Vec3f fn_8023BE1C(char*, int, Vec3f*);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3 in a4=3   bone-space point to world
int fn_802ABEEC(char*, int);
}
// Fire the charged shot of a player component (s; *s = player) unless move 0x7100 is already playing: the refire
// time +0x32c is set; with the charge enabled and at least 600 in the power meter, the move starts, 500 is taken,
// the shot velocity (+0x330) becomes 4.5 along the player's forward axis and the muzzle (+0x33c) the point
// (0, -0.4, 0.25) in the player's frame taken through the named bone; then the shot is launched.
extern "C" void fn_8012F080(char* s)
{
    if ((S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0) == 0x7100) return;
    F(F32, s, 0x32c) = lbl_803D527C[0] + 0.1f;
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) == 0) return;
    if (fn_8011A730(F(GP(char), F(GP(char), s, 0), 0x5bf8)) == 0) return;
    if (OLt(fn_80182684(F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x14), 600.0f)) return;
    fn_801187FC(F(GP(char), s, 0), 0x7100, 1, 1, 0, 1);
    fn_8011B0F8(F(GP(char), F(GP(char), s, 0), 0x5bf8), 500.0f, 0);
    volatile float zero = 0.0f;
    F32* m = (F32*)(F(GP(char), s, 0) + 0x40);
    float x = zero;
    float vx = x * m[0] + m[6] * 4.5f;
    float vz = x * m[2] + m[8] * 4.5f;
    float vy = x * m[1] + m[7] * 4.5f;
    F(F32, s, 0x330) = vx;
    F(F32, s, 0x334) = vy;
    F(F32, s, 0x338) = vz;
    PORT_TEMP0(Vec3f, l);
    PORT_TEMP0(Vec3f, p);
    m = (F32*)(F(GP(char), s, 0) + 0x40);
    x = zero;
    l.x = m[6] * 0.25f + (x * m[0] + m[3] * -0.4f);
    l.z = m[8] * 0.25f + (x * m[2] + m[5] * -0.4f);
    l.y = m[7] * 0.25f + (x * m[1] + m[4] * -0.4f);
    int bone = fn_8023B99C(F(GP(char), s, 0), lbl_8034B96C);
    p = fn_8023BE1C(F(GP(char), s, 0), bone, &l);
    F(F32, s, 0x33c) = p.x;
    F(F32, s, 0x340) = p.y;
    F(F32, s, 0x344) = p.z;
    fn_801194EC(F(GP(char), s, 0), (Vec3f*)(s + 0x33c), (Vec3f*)(s + 0x330));
}
