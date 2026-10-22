// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=3,a1+0x1b0=0,a1+0x1b8=0x41200000,a1+0x1a4=0x40a00000 PPC_FEWVALS=4
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=3,a1+0x1b0=1,a1+0x1b8=0x41200000,a1+0x1a4=0x40a00000 PPC_FEWVALS=4
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=3,a1+0x1b0=2,a1+0x1b8=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=1,a1+0x1b0=0,a1+0x1b8=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=5,a1+0x1b0=0,a1+0x1b8=0x3f800000,a1+0x1a4=0x40000000 PPC_RETF=V=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=2,a1+0x1b0=0,a1+0x1b8=0x3f800000 PPC_RETF=V=30.0
// ppcdiff-run: PPC_POKE=a1+0x114=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern U32 lbl_803D5268[];               // frame time in ms
void fn_802D2A60(void*);
}
struct W {
    char pad[0x198];
    VS8(a) VS8(b) VS1(c)
    virtual void SetHeight(float h);                 // 17
    VS1(d)
    virtual void SetPos(float x, float y);           // 19
    virtual void GetPos(F32* x, F32* y);             // 20
    VS8(e) VS8(f) VS8(g) VS8(h)
    virtual void Hide();                             // 53
    VS8(i) VS3(j)
    virtual float Height();                          // 65
};
// Update of a scrolling line list (s): after the base update, if visible: the parent's height gives the number of
// lines that fit (line height +0x1b8); with more room than lines (+0x1a0) the parent is resized. The scroll offset
// +0x1a4 advances by speed +0x1a8 * frame ms * 0.001 while the lines do not fit or mode +0x1b0 > 0, else it is 0.
// Mode 2 moves the single block +0x19c left by the offset; otherwise each line (0x1ec apart) is placed at
// line * height - offset, or hidden when outside 0..parent height.
extern "C" void fn_802D9240(char* s)
{
    fn_802D2A60(s);
    if (F(S32, s, 0x114) == 0) return;
    float h = F(GP(W), s, 0)->Height();
    float lh = F(F32, s, 0x1b8);
    float n = h / lh;
    if (!OLe(n, (float)F(S32, s, 0x1a0))) F(GP(W), s, 0)->SetHeight(n * lh);
    float off;
    if (OLt(n, (float)F(S32, s, 0x1a0)) || F(S32, s, 0x1b0) > 0) {
        volatile float dt = (float)lbl_803D5268[0] * 0.001f;
        off = F(F32, s, 0x1a8) * dt + F(F32, s, 0x1a4);
    } else
        off = 0.0f;
    F(F32, s, 0x1a4) = off;
    if (F(S32, s, 0x1b0) == 2) {
        PORT_TEMP0(F32, x);
        PORT_TEMP0(F32, y);
        F(GP(W), s, 0x19c)->GetPos(&x, &y);
        F(GP(W), s, 0x19c)->SetPos(x - F(F32, s, 0x1a4), 0.0f);
        return;
    }
    for (int i = 0; i < F(S32, s, 0x1a0); i++) {
        float y = F(F32, s, 0x1b8) * (float)i - F(F32, s, 0x1a4);
        W* c = (W*)(F(GP(char), s, 0x19c) + i * 0x1ec);
        if (OLt(y, 0.0f) || !OLe(y, h)) c->Hide();
        else c->SetPos(0.0f, y);
    }
}
