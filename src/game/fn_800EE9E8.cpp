// ppcdiff: vstk=0   (the text buffer handed to SetText is filled by the stubbed sprintf)
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x3f000000,a1+0x20=0,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3c000000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x3f000000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x3f000000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3c000000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0,a1+0x10=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x42f00000,a1+0x18=0x42f20000,a1+0x20=1,a1+0x24=0,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3fc00000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=1
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0x3e800000,a1+0x10=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3f000000,a1+0x18=0x40400000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x3c000000,a1+0x18=0x42f20000,a1+0x20=0,a1+0x24=0x3e800000,a1+0x10=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D5278=0x3c888889,a1+0x14=0x40000000,a1+0x18=0x40400000,a1+0x20=1,a1+0x24=0,a1+0x10=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern char lbl_803D5340[];              // message hub
extern char lbl_8035E118[], lbl_8035E120[];     // tick sound, last-second sound
extern char lbl_8035E128[], lbl_8035E138[];     // text format and its prefix
int fn_8018E650(char*, const char*, ...);       // out a1=4   (sprintf)
void fn_801C09A4(char*, int, float, float);     // play a sound
void fn_801CA6EC(void*, int, void*, void*, void*);     // post a message
}
struct Text { char pad[0x198]; VS6(a) virtual void Show(); VS8(b) VS8(c) virtual void SetScale(float, float);
              VS8(d) VS8(e) VS8(f) VS4(g) virtual void Layout();
              VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS1(n) virtual void SetText(char*); };
// fctiwz: truncation that saturates; NaN gives 0x80000000.
static inline S32 Trunc(float f)
{
    if (FcNan(f))
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
// Countdown timer display (s; time left s+0x14, running flag s+0x10, text widget s+0x1c): each whole second below
// the last announced one (s+0x18) ticks and pulses the text for half a second (s+0x24), the last second has its own
// sound once (s+0x20); the text shows minutes and seconds; when the time runs out message 0x800ce is posted.
extern "C" void fn_800EE9E8(char* s)
{
    float t = F(F32, s, 0x14);
    int mins = Trunc(t * 0.01666666753590107f);
    int secs = Trunc(t - (float)(mins * 60));
    if (!OGe(t, F(F32, s, 0x18)) && !OLe(t, 1.5f)) {
        fn_801C09A4(lbl_8035E118, 0, 1.0f, 0.0f);
        F(F32, s, 0x18) = F(F32, s, 0x18) - 1.0f;
        F(F32, s, 0x24) = 0.5f;
    }
    if (F(S32, s, 0x20) == 0 && !OGe(F(F32, s, 0x14), 1.0f)) {
        fn_801C09A4(lbl_8035E120, 0, 1.0f, 0.0f);
        F(S32, s, 0x20) = 1;
    }
    if (!OLe(F(F32, s, 0x24), 0.0f)) {
        float p = F(F32, s, 0x24) - lbl_803D5278;
        float base = F(F32, s, 0x28);
        F(F32, s, 0x24) = p;
        F(GP(Text), s, 0x1c)->SetScale(base, base + (p + p));
    } else {
        float base = F(F32, s, 0x28);
        F(GP(Text), s, 0x1c)->SetScale(base, base);
    }
    PORT_TEMP0(char, buf[0x40]);
    fn_8018E650(buf, lbl_8035E128, lbl_8035E138, mins, secs);
    F(GP(Text), s, 0x1c)->SetText(buf);
    F(GP(Text), s, 0x1c)->Layout();
    F(GP(Text), s, 0x1c)->Show();
    float left = F(F32, s, 0x14);
    if (!OLe(left, 0.0f) && F(S32, s, 0x10) != 0) {
        left = left - lbl_803D5278;
        F(F32, s, 0x14) = left;
        if (!OGt(left, 0.0f))
            fn_801CA6EC(lbl_803D5340, 0x800ce, 0, 0, 0);
    }
}
