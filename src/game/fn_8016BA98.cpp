#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern GP(char) lbl_80404F64;            // game globals
extern GP(char) lbl_80404EDC;            // HUD / session
extern GP(char) lbl_8040596C;
extern char lbl_80399440[];              // level table (0x34 bytes each, flags at +0x20)
extern U32 lbl_803A150C[];               // player colours
extern char lbl_8035E240[];              // wrong-way text
extern char lbl_8034BB90[];              // ""
void fn_802D3ED8(void*, int, int, int, int);
void fn_802D3300(char*, int, int, int, int);       // colour
void fn_802D30C8(char*, float, float);             // scale
void fn_802D309C(void*, float, float);             // anchor
void fn_802D3004(void*, float, float);             // position
void fn_802D7018(void*, const char*);              // text
void fn_802D3E3C(void*);                           // hide
void fn_802D2A60(void*);                           // update
void fn_802D33CC(void*, unsigned);
void fn_802D8B20(void*, float);
void fn_80177BC0(char*);
void fn_80177BD4(void*);
void fn_802F59D4(char*);
void fn_802F7158(char*);
}
static inline int Trunc(float f)
{
    if ((*(unsigned*)&f & 0x7fffffffu) > 0x7f800000u)
        return (int)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (int)0x80000000;
    return (int)f;
}
static inline float Row(char* s, float base) { return (float)F(U32, F(GP(char), s, 0), 0x60fc) * 240.0f + base; }
// Board ride: reset the ride state and physics tuning and lay out the three HUD texts (warning, timer, score) in the
// player's half of the screen (240 pixels per player).
extern "C" void fn_8016BA98(char* s)
{
    F(F32, s, 0x9c8) = 150.0f;
    F(S32, s, 0x998) = 0;
    F(F32, s, 0x9d0) = 0.0f;
    F(F32, s, 0x9d4) = 0.0f;
    F(F32, s, 0xbec) = 0.0f;
    F(F32, s, 0xbf0) = -9.8f;
    F(F32, s, 0xbf4) = 0.0f;
    F(F32, s, 0x99c) = 0.0f;
    F(F32, s, 0xbe0) = 0.0f;
    F(F32, s, 0xbe8) = 0.0f;
    F(F32, s, 0xbe4) = 0.0f;
    F(F32, s, 0x9c4) = -11.8f;
    F(F32, s, 0x9bc) = 0.25f;
    F(F32, s, 0x9a8) = 3.0f;
    F(F32, s, 0x9b0) = 1.05f;
    F(F32, s, 0x9a4) = 0.05f;
    F(F32, s, 0x99c) = 0.0f;
    F(F32, s, 0x9f4) = 0.0f;
    F(F32, s, 0x9f8) = 0.0f;
    F(F32, s, 0x9ac) = 1.0f;
    F(F32, s, 0x9b8) = 1.0f;
    F(F32, s, 0x9a0) = 0.0f;
    F(F32, s, 0x9b4) = 0.0f;
    F(F32, s, 0x9fc) = 0.1f;
    F(S32, s, 0xa4c) = Trunc(F(F32, F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x3c));
    char* warn = s + 0x370;
    fn_802D3ED8(warn, 1, 0xff, 2, 2);
    fn_802D3300(warn, 0xff, 0x20, 0x20, 0xff);
    fn_802D30C8(warn, 1.5f, 1.5f);
    fn_802D309C(warn, 0.5f, 0.5f);
    fn_802D3004(warn, 320.0f, Row(s, 120.0f));
    fn_802D7018(warn, lbl_8035E240);
    fn_802D3E3C(warn);
    fn_802D2A60(warn);
    F(F32, s, 0xa10) = 0.0f;
    char* text = s + 0x55c;
    float y = Row(s, 44.0f);
    fn_802D3ED8(text, 1, 0xff, 2, 2);
    fn_802D33CC(text, lbl_803A150C[F(S32, F(GP(char), s, 0), 0x60fc)]);
    fn_802D30C8(text, 1.0f, 1.0f);
    fn_802D309C(text, 0.0f, 0.5f);
    fn_802D3004(text, 32.0f, y);
    fn_802D7018(text, lbl_8034BB90);
    fn_802D2A60(text);
    char* mid = s + 0x748;
    fn_802D3ED8(mid, 1, 0xff, 2, 2);
    fn_802D3300(mid, 0xff, 0xff, 0x20, 0xff);
    fn_802D30C8(mid, 0.75f, 0.75f);
    fn_802D309C(mid, 0.5f, 0.5f);
    fn_802D8B20(mid, 0.5f);
    U32 lvf = F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    int split = 0;
    if ((lvf & 0x10) || (F(S32, lbl_80404EDC, 0xf0) != 0 && (lvf & 0x40)))
        split = 1;
    if (split)
        fn_802D3004(mid, 157.0f, Row(s, 125.0f));
    else
        fn_802D3004(mid, 317.0f, Row(s, 125.0f));
    fn_802D7018(mid, lbl_8034BB90);
    fn_802D2A60(mid);
    char* sc = s + 0xa5c;
    fn_80177BC0(sc);
    F(F32, s, 0xa00) = 0.0f;
    F(F32, s, 0x938) = 10.0f;
    F(S32, s, 0x93c) = 0;
    F(F32, s, 0x934) = 0.0f;
    fn_80177BD4(sc);
    char* x = F(GP(char), F(GP(char), s, 0), 0x6360);
    if (x != 0) {
        fn_802F59D4(x);
        if (F(S32, F(GP(char), s, 0), 0x60fc) + 1 == F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x10))
            fn_802F7158(lbl_8040596C);
    }
    F(S32, s, 0x960) = 0;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=0,0x92606360=0,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=3,0x92630010=2,0x803994fc=0x40,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=1,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=3,0x92630010=2,0x803994fc=0x50,0x80404EDC=0x92640000,0x926400f0=1,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=0,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x92630010=2,0x80399564=0,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=1,0x92606360=0,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=3,0x92630010=2,0x803994fc=0x40,0x80404EDC=0x92640000,0x926400f0=1,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=0,0x92606360=0,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=4,0x92630010=1,0x80399530=0x50,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=1,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x92630010=1,0x80399564=0,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=0,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=3,0x92630010=2,0x803994fc=0,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=1,0x92606360=0,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=4,0x92630010=2,0x80399530=0x40,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=0,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x92630010=2,0x80399564=0x50,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=1,0x92606360=0,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x92630010=2,0x80399564=0x50,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=0,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=5,0x92630010=2,0x80399564=0x40,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,0x926060fc=1,0x92606360=0x92610000,0x80404F64=0x92620000,0x926203a0=0x92630000,0x92630004=4,0x92630010=1,0x80399530=0x50,0x80404EDC=0x92640000,0x926400f0=0,0x92605bf8=0x92650000
