#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
// gptr=lbl_80404EDC
extern GP(char) lbl_80404F64;               // game globals (+0x3a0 level state, +0x3dc players, +0x3e4 count)
extern GP(char) lbl_80404EDC;               // front-end state
extern char lbl_80399440[];              // level table, 0x34-byte entries from +0x20
extern S32 lbl_804050E8;
int fn_8010F17C(char*);
}

// HUD sprite (vptr +0x198): vtable entries 0x38 Refresh, 0xa0 SetPos, 0xc0 Scale, 0xc8, 0xd0 (one float), 0x100 SetColor4,
// 0x1a0 Show, 0x1b0 Hide, 0x2a0 SetUV.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define H0(o, d) VFN(void, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define H1(o, d, a) VFN(void, (char*, float), o, 0x198, d)(VTHIS(o, 0x198, d), a)
#define H2(o, d, a, b) VFN(void, (char*, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b)
#define H4(o, d, a, b, c, e) VFN(void, (char*, float, float, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c, e)
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Rec { GP(char) w[6]; };
extern "C" Rec lbl_803BF7B8[];

#define R lbl_803BF7B8[i]
#define EACH(d) do { H0(R.w[0], d); H0(R.w[1], d); H0(R.w[2], d); H0(R.w[3], d); H0(R.w[4], d); H0(R.w[5], d); } while (0)

// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=1.0 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=1.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=1.0 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=1.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x10,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x10,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0,0x803BF7B8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803BF7B8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7d4=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7d8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7dc=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7e0=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7e4=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003e4=0
// Level-intro HUD (six sprites per player): hide when disabled, else show, fade by t and place.
extern "C" void fn_8004FFCC(int i, float t) {
    unsigned fl = F(U32, lbl_80399440, 0x20 + F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    int c1 = 0;
    if (fl & 0x10) c1 = 1;
    else if (F(S32, lbl_80404EDC, 0xf0) != 0 && (fl & 0x40)) c1 = 1;
    float d = 1.0f;
    if (c1) d = 2.0f;
    float x = 0.0f;
    if (i == 1) x = 240.0f;
    if (lbl_804050E8 != 0 || fn_8010F17C(((Globals*)lbl_80404F64)->Get(i)) == 0) {
        if (R.w[0]) EACH(0x1b0);
        if (R.w[0]) EACH(0x38);
        return;
    }
    if (R.w[0]) EACH(0x1a0);
    if (R.w[0] && R.w[1] && R.w[2] && R.w[3] && R.w[4] && R.w[5]) {
        float y = x + 330.0f / d;
        H2(R.w[0], 0xa0, 600.0f, y);
        H2(R.w[5], 0xa0, 599.0f, y - 135.0f / d);
        if (t > 0.5f) {
            float c = (t - 0.5f) + (t - 0.5f);
            H4(R.w[1], 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
            H4(R.w[1], 0x2a0, 0.0f, 0.0f, 1.0f - c, 1.0f);
            H2(R.w[1], 0xc0, 1.6f / d, 1.2f / d);
            H2(R.w[1], 0xc8, 0.906f, 0.781f);
            H1(R.w[1], 0xd0, 90.0f);
            H2(R.w[1], 0xa0, 3.0f / d + 600.0f, y + 3.0f / d);
            H0(R.w[3], 0x1a0);
            if (t >= 1.0f) H0(R.w[4], 0x1a0);
            else H0(R.w[4], 0x1b0);
            H4(R.w[2], 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
            H4(R.w[2], 0x2a0, 1.0f - c, 0.0f, 1.0f, 1.0f);
            H2(R.w[2], 0xc0, 1.6f / d, 1.2f / d);
            H2(R.w[2], 0xc8, 0.906f, 0.781f);
            H1(R.w[2], 0xd0, 90.0f);
            H2(R.w[2], 0xa0, 3.0f / d + 600.0f, x + 330.0f / d + 3.0f / d);
        } else {
            float c = t + t;
            H4(R.w[2], 0x2a0, 1.0f, 0.0f, 1.0f, 1.0f);
            H2(R.w[2], 0xc0, 1.6f / d, 1.2f / d);
            H2(R.w[2], 0xc8, 0.906f, 0.781f);
            H1(R.w[2], 0xd0, 90.0f);
            H2(R.w[2], 0xa0, 3.0f / d + 600.0f, y + 3.0f / d);
            if (t == 0.5f) H0(R.w[3], 0x1a0);
            else H0(R.w[3], 0x1b0);
            H0(R.w[4], 0x1b0);
            H4(R.w[1], 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
            H4(R.w[1], 0x2a0, 1.0f - c, 0.0f, 1.0f, 1.0f);
            H2(R.w[1], 0xc0, 1.6f / d, 1.2f / d);
            H2(R.w[1], 0xc8, 0.906f, 0.781f);
            H1(R.w[1], 0xd0, 90.0f);
            H2(R.w[1], 0xa0, 3.0f / d + 600.0f, x + 330.0f / d + 3.0f / d);
        }
        if (R.w[0]) EACH(0x38);
    }
}
