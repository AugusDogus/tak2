// ppcdiff-run: --sane PPC_VRET=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=0,0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x28
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=2,0x92005be0=0x92400000,0x92400004=0x92410000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=2,0x92005be0=0x92400000,0x92400004=0x92410000,0x92410000=0,0x92410004=0,0x92410008=0
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_8040572C;               // cameras (0xe0 bytes each)
void fn_800FE714(void*, int, float, float);
void fn_800FE834(char*, int, float);
void fn_800FE91C(void*, int, float);
char* fn_8021467C(void*, int);           // camera mode object by id
}
struct Cam { char pad[0xc]; VS4(a) virtual int Mode(); };
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline char* CamRec(char* pl) { return lbl_8040572C + F(S32, pl, 0x60fc) * 0xe0; }
// Override (on) or restore the settings of the player's camera while it is in mode 10: on the first override the
// three current values are saved (+0x5bd0..+0x5bd8) and replaced by the top entry of the override stack (+0x5be0,
// count +0x5be4; components ~0 are left alone) or by the defaults 2 / 3 (1 in level 0x28) / -3; restoring puts the
// saved values back with blend mode 2. The flag +0x84 of the player's camera record is raised during the change.
extern "C" void fn_8010F7AC(char* pl, int on)
{
    char* cm = F(GP(char), pl, 0x5bc4);
    Cam* cur = F(GP(Cam), cm, 0x80);
    int mode = 0;
    if (cur != 0) mode = cur->Mode();
    if (mode != 0xa) return;
    char* c = fn_8021467C(cm + 0x70, 0xa);
    if (on != 0) {
        if (F(S32, pl, 0x5bdc) != 0) return;
        F(F32, pl, 0x5bd0) = F(F32, c, 0xfc);
        F(F32, pl, 0x5bd4) = F(F32, c, 0x104);
        F(F32, pl, 0x5bd8) = F(F32, c, 0x14c);
        F(S32, CamRec(pl), 0x84) = 1;
        S32 n = F(S32, pl, 0x5be4) - 1;
        if (n >= 0) {
            float v = F(F32, F(GP(char), F(GP(char), pl, 0x5be0), n * 4), 8);
            if (!OLt(Fabs(v), 1e-07f)) fn_800FE91C(c, 1, v);
            v = F(F32, F(GP(char), F(GP(char), pl, 0x5be0), n * 4), 4);
            if (!OLt(Fabs(v), 1e-07f)) fn_800FE834(c, 1, v);
            v = F(F32, F(GP(char), F(GP(char), pl, 0x5be0), n * 4), 0);
            if (!OLt(Fabs(v), 1e-07f)) fn_800FE714(c, 1, v, 1.0f);
        } else {
            fn_800FE91C(c, 1, 2.0f);
            if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x28) fn_800FE834(c, 1, 1.0f);
            else fn_800FE834(c, 1, 3.0f);
            fn_800FE714(c, 1, -3.0f, 1.0f);
        }
        F(S32, CamRec(pl), 0x84) = 0;
        F(S32, pl, 0x5bdc) = 1;
    } else {
        if (F(S32, pl, 0x5bdc) == 0) return;
        F(S32, CamRec(pl), 0x84) = 1;
        fn_800FE714(c, 2, F(F32, pl, 0x5bd0), 1.0f);
        fn_800FE834(c, 2, F(F32, pl, 0x5bd4));
        fn_800FE91C(c, 2, F(F32, pl, 0x5bd8));
        F(S32, CamRec(pl), 0x84) = 0;
        F(S32, pl, 0x5bdc) = 0;
    }
}
