// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=0x804050E4=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0xc0a00000
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x40600000,0x80404F64=0x92100000,0x92100034=1,a1+0=0
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x40600000,0x80404F64=0x92100000,0x92100034=1,a1+0=1,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x40200000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=0
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x3fc00000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x3f000000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0xbf000000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: --sane PPC_POKE=0x804050E4=0,a1+0x14=0x41200000,0x80404F64=0x92100000,0x92100034=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x804050E4=0,0x80404F64=0x92100000,0x92100034=0 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_804050E4;                 // paused
extern GP(char) lbl_80404F64;
extern U32 lbl_803D5268[];               // frame time in ms
}
struct Widget {
    char pad[0x198];
    VS6(a)
    virtual void Refresh();                              // 6
    VS5(b)
    virtual void SetImage(int id, int a, int b, int c);  // 12
    VS8(c) VS8(d) VS8(e) VS8(f) VS7(g)
    virtual void Update();                               // 52
};
static inline S32 Trunc(float f)
{
    if ((*(unsigned*)&f & 0x7fffffffu) > 0x7f800000u)
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
// Update of the start countdown (o; widget +0x18, seconds left +0x14), not while paused: below -1 it is finished
// (+8 = 1). Unless a cutscene runs (+0x34 of the game) and the countdown is not started (+0), the digit image of
// the current second (3, 2, 1, go = 0x19..0x16) is shown and the widget refreshed; while running (+0x10) the time
// drops by the frame time, and once below 0 it is parked at -2.
extern "C" void fn_800EE2E8(char* o)
{
    if (lbl_804050E4 != 0) return;
    S32 t = Trunc(F(F32, o, 0x14));
    if (t < -1) {
        F(S32, o, 8) = 1;
        return;
    }
    if (F(S32, lbl_80404F64, 0x34) != 0 && F(S32, o, 0) == 0) return;
    if (t == 3) F(GP(Widget), o, 0x18)->SetImage(0x19, 0, 1, 1);
    if (Trunc(F(F32, o, 0x14)) == 2) F(GP(Widget), o, 0x18)->SetImage(0x18, 0, 1, 1);
    if (Trunc(F(F32, o, 0x14)) == 1) F(GP(Widget), o, 0x18)->SetImage(0x17, 0, 1, 1);
    if (Trunc(F(F32, o, 0x14)) == 0) F(GP(Widget), o, 0x18)->SetImage(0x16, 0, 1, 1);
    F(GP(Widget), o, 0x18)->Update();
    F(GP(Widget), o, 0x18)->Refresh();
    if (F(S32, o, 0x10) != 0) F(F32, o, 0x14) = F(F32, o, 0x14) - (float)lbl_803D5268[0] * 0.001f;
    if (Trunc(F(F32, o, 0x14)) < 0) F(F32, o, 0x14) = -2.0f;
}
