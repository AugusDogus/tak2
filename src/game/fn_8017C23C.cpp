// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000,0x92200164=1 PPC_VRET=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000,0x92200164=0 PPC_VRET=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000 PPC_VRET=3 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0x92300000 PPC_VRET=15
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001bc=1,0x92000000=0x92100000,0x921060fc=1,0x8040572C=0x92200000,0x92200160=0 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_8040572C;               // cameras (0xe0 bytes each)
void fn_80151F18(char*);
int fn_80214620(void*, int);             // camera mode switch
}
struct Meter { char pad[4]; VS1(a) virtual void Read(F32* out); };
struct CamMode { char pad[0xc]; VS4(a) virtual int Mode(); };
static inline char* CamRec(char* s) { return lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0; }
// Steering targets of the ride state (s; handle +0xf0): the handle's +0x6d0 follows +0x140 and +0x6cc is -18 while
// boosting (+0x1bc; the player's camera is then switched to mode 15, saving the view for blending) or 0. The turn
// target +0x6c4 is linear in the input v (handle +0x688) up to the threshold +0x164, and beyond it a cubic in
// 1.57 (coefficients +0x1a0..+0x1ac) plus +0x1b8, mirrored for negative input; +0x6c8 follows +0x148.
extern "C" void fn_8017C23C(char* s)
{
    PORT_TEMP0(F32, tmp);
    float v = F(F32, F(GP(char), s, 0xf0), 0x688);
    bool neg = OLt(v, 0.0f);
    float k = 1.5700000524520874f;
    F(GP(Meter), F(GP(char), s, 0), 0x3ec)->Read(&tmp);
    float w = F(F32, s, 0x140);
    if (F(S32, s, 0x1bc) != 0) {
        char* h = F(GP(char), s, 0xf0);
        F(F32, h, 0x6d0) = w;
        F(F32, h, 0x6cc) = -18.0f;
        CamMode* cur = F(GP(CamMode), CamRec(s), 0x80);
        int mode = 0;
        if (cur != 0) mode = cur->Mode();
        if (mode != 0xf) {
            char* cm = CamRec(s);
            if (fn_80214620(cm + 0x70, 0xf) != 0) {
                F(F32, cm, 0x8c) = 0.0f;
                if (F(S32, cm, 0x84) != 0) {
                    F(F32, cm, 0x8c) = F(F32, cm, 0x88);
                    U32 wx = F(U32, cm, 0x40), wz = F(U32, cm, 0x48), wy = F(U32, cm, 0x44);
                    F(U32, cm, 0x94) = wx;
                    F(U32, cm, 0x9c) = wz;
                    F(U32, cm, 0x98) = wy;
                    for (int i = 0; i < 9; i++) F(F32, cm, 0xa0 + i * 4) = F(F32, cm, 0x4c + i * 4);
                }
            }
        }
    } else {
        char* h = F(GP(char), s, 0xf0);
        F(F32, h, 0x6d0) = w;
        F(F32, h, 0x6cc) = 0.0f;
    }
    float turn;
    if (!OGt(v, F(F32, s, 0x164))) {
        turn = F(F32, s, 0x19c) * k * v + F(F32, s, 0x1b8);
    } else {
        float p = ((F(F32, s, 0x1a0) * k + F(F32, s, 0x1a4)) * k + F(F32, s, 0x1a8)) * k + F(F32, s, 0x1ac);
        turn = p + F(F32, s, 0x1b8);
        if (neg) turn = -turn;
    }
    char* h = F(GP(char), s, 0xf0);
    float side = F(F32, s, 0x148);
    F(F32, h, 0x6c4) = turn;
    F(F32, h, 0x6c8) = side;
    fn_80151F18(F(GP(char), s, 0xf0));
}
