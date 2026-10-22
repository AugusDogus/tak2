// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=0 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=1 PPC_RETF=fn_80182684=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=0 PPC_RETF=fn_80182684=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=5,fn_8011A730=1 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=5,fn_8011A730=1 PPC_RETF=fn_80182684=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=5,fn_8011A730=1 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=1 PPC_RETF=fn_80182684=0.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=0 PPC_RETF=fn_80182684=0.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=0 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=5,fn_8011A730=0 PPC_RETF=fn_80182684=5.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=0 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=1 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=0 PPC_RETF=fn_80182684=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=1 PPC_RETF=fn_80182684=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=5,fn_8011A730=1 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=0 PPC_RETF=fn_80182684=0.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41300000,0x92302824=0,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x7101,fn_8011A730=0 PPC_RETF=fn_80182684=0.0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92105bf8=0x92200000,a1+0xf0=0x92300000,0x803D527C=0x41200000,a1+0x32c=0x41100000,0x92302824=1,0x92100328=0x3f800000 PPC_RET=fn_802ABEEC=0x101,fn_8011A730=0 PPC_RETF=fn_80182684=5.0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_803D525C[];              // frame clock (+0x20 game time)
extern char lbl_8034B96C[];              // "head"
extern char lbl_80360F4C[];              // input name
void fn_801150F4(char*, const char*, int, int);
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8012F080(char*);
void fn_8012F8C8(char*);
float fn_80182684(char*, int);
int fn_8023B99C(char*, const char*);     // bone index
Vec3f fn_8023BF5C(void*, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)       // out a1=3   (bone position)
int fn_802ABEEC(char*, int);             // current animation id of a channel
}
// Breath-attack tick of a player component (s; *s = player). In animation 0x7101 the stream direction (s+0x330 =
// 4 units along the player's forward axis) and origin (s+0x33c = head bone + (0, 0.025, 0.3) in the player's frame)
// are refreshed; once the repeat time (s+0x32c) has passed, the attack either fires again (standing on the right
// ground, item meter at least player+0x328: consume the input, drain the meter, next shot in 0.1 s) or ends
// (fn_8012F8C8). Animation 0x101 starts it (fn_8012F080).
extern "C" void fn_8012F490(char* s)
{
    int a = (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0);
    if (a == 0x7101) {
        volatile float zero = 0.0f;
        const F32* M = &F(F32, F(GP(char), s, 0), 0x40);
        float x0 = zero;
        float dx = x0 * M[0] + M[6] * 4.0f;
        float dz = x0 * M[2] + M[8] * 4.0f;
        float dy = x0 * M[1] + M[7] * 4.0f;
        F(F32, s, 0x330) = dx;
        F(F32, s, 0x338) = dz;
        F(F32, s, 0x334) = dy;
        char* pl = F(GP(char), s, 0);
        M = &F(F32, pl, 0x40);
        float o0 = zero;
        float ox = M[6] * 0.30000001192092896f + (o0 * M[0] + M[3] * 0.02500000037252903f);
        float oz = M[8] * 0.30000001192092896f + (o0 * M[2] + M[5] * 0.02500000037252903f);
        float oy = M[7] * 0.30000001192092896f + (o0 * M[1] + M[4] * 0.02500000037252903f);
        int bone = fn_8023B99C(pl, lbl_8034B96C);
        PORT_TEMP0(Vec3f, h);
        h = fn_8023BF5C(F(GP(void), s, 0), bone);
        float x = h.x + ox, y = h.y + oy, z = h.z + oz;
        F(F32, s, 0x33c) = x;
        F(F32, s, 0x344) = z;
        F(F32, s, 0x340) = y;
        if (!OGe(F(F32, s, 0x32c), F(F32, lbl_803D525C, 0x20))) {
            bool again = false;
            if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0 && fn_8011A730(F(GP(char), F(GP(char), s, 0), 0x5bf8)) != 0) {
                pl = F(GP(char), s, 0);
                float need = F(F32, pl, 0x328);
                if (!OLt(fn_80182684(F(GP(char), pl, 0x5bf8), 0x14), need))
                    again = true;
            }
            if (again) {
                fn_801150F4(F(GP(char), s, 0), lbl_80360F4C, 0, 0);
                pl = F(GP(char), s, 0);
                fn_8011B0F8(F(GP(char), pl, 0x5bf8), F(F32, pl, 0x328), 0);
                F(F32, s, 0x32c) = F(F32, lbl_803D525C, 0x20) + 0.10000000149011612f;
            } else {
                fn_8012F8C8(s);
            }
        }
    } else if (a == 0x101) {
        fn_8012F080(s);
    }
}
