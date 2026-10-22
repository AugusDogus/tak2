#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) lbl_80404F64;               // game globals (+0x3a0 level state, +0x3dc players, +0x3e4 count)
extern GP(char) lbl_80404EDC;               // front-end state
extern char lbl_80399440[];              // level table, 0x34-byte entries from +0x20
extern S32 lbl_804050E8;
int fn_8010F17C(char*);
}

// HUD widget (vptr +0x198): vtable entries 0x38 Refresh, 0xa0 SetPos, 0xc0 Scale, 0x100 SetColor4, 0x1a0 Show, 0x1b0 Hide, 0x2a0 SetUV.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define HCALL0(o, d) VFN(void, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define HCALL2(o, d, a, b) VFN(void, (char*, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b)
#define HCALL4(o, d, a, b, c, e) VFN(void, (char*, float, float, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c, e)
typedef char Hud;
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Pair { GP(char) a; GP(char) b; };
extern "C" Pair lbl_803BF7E8[];

// Health/HUD bar for player i: fades in/out the two sprites by t and positions them.
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803BF7E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803BF7F4=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0,0x803BF7E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0
extern "C" void fn_800513F8(int i, float t) {
    unsigned fl = F(U32, lbl_80399440, 0x20 + F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    int c1 = 0;
    if (fl & 0x10) c1 = 1;
    else if (F(S32, lbl_80404EDC, 0xf0) != 0 && (fl & 0x40)) c1 = 1;
    float d = 1.0f;
    if (c1) d = 2.0f;
    float x = 0.0f;
    if (i == 1) x = 240.0f;
    if (lbl_804050E8 != 0 || fn_8010F17C(((Globals*)lbl_80404F64)->Get(i)) == 0) {
        if (lbl_803BF7E8[i].a) {
            HCALL0(lbl_803BF7E8[i].a, 0x1b0);
            HCALL0(lbl_803BF7E8[i].b, 0x1b0);
        }
        if (lbl_803BF7E8[i].a) {
            HCALL0(lbl_803BF7E8[i].a, 0x38);
            HCALL0(lbl_803BF7E8[i].b, 0x38);
        }
        return;
    }
    if (lbl_803BF7E8[i].a) {
        HCALL0(lbl_803BF7E8[i].a, 0x1a0);
        HCALL0(lbl_803BF7E8[i].b, 0x1a0);
    }
    if (lbl_803BF7E8[i].a && lbl_803BF7E8[i].b) {
        float y = x + 330.0f / d;
        HCALL2(lbl_803BF7E8[i].a, 0xa0, 580.0f, y);
        if (t > 0.5f) {
            float c = (t - 0.5f) + (t - 0.5f);
            HCALL4(lbl_803BF7E8[i].b, 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
            HCALL4(lbl_803BF7E8[i].b, 0x2a0, 0.0f, 0.0f, c, 1.0f);
            HCALL2(lbl_803BF7E8[i].b, 0xc0, 1.5f, 1.25f);
            HCALL2(lbl_803BF7E8[i].b, 0xa0, 3.0f / d + 600.0f - 22.0f, y + 3.0f / d);
        } else {
            float c = t + t;
            HCALL4(lbl_803BF7E8[i].b, 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
            HCALL4(lbl_803BF7E8[i].b, 0x2a0, 0.0f, 0.0f, c, 1.0f);
            HCALL2(lbl_803BF7E8[i].b, 0xc0, 1.5f, 1.25f);
            HCALL2(lbl_803BF7E8[i].b, 0xa0, 3.0f / d + 600.0f - 22.0f, y + 3.0f / d - 1.0f);
        }
        if (lbl_803BF7E8[i].a) {
            HCALL0(lbl_803BF7E8[i].a, 0x38);
            HCALL0(lbl_803BF7E8[i].b, 0x38);
        }
    } 
}
