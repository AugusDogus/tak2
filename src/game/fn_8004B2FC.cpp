#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) lbl_80404F64;               // game globals (+0x3a0: level state)
extern GP(char) lbl_80404EDC;               // front-end state
extern char lbl_80399440[];              // level flag table (0x34-byte entries from +0x20)
}

#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
// 0x19c-byte sprite widget, vptr at +0x198; vtable entries 0x68 Init, 0x78 Reset, 0xe8 SetPos, 0x100 SetColor, 0x190 SetFlags,
// 0x1a0 Show, 0x1b0 Hide, 0x208 Width.
static inline void Init(char* s, int a, int b, int c, int d) { VFN(void, (char*, int, int, int, int), s, 0x198, 0x68)(VTHIS(s, 0x198, 0x68), a, b, c, d); }
static inline void Reset(char* s) { VFN(void, (char*), s, 0x198, 0x78)(VTHIS(s, 0x198, 0x78)); }
static inline void SetPos(char* s, float x, float y) { VFN(void, (char*, float, float), s, 0x198, 0xe8)(VTHIS(s, 0x198, 0xe8), x, y); }
static inline void SetColor(char* s, float r, float g, float b, float a) { VFN(void, (char*, float, float, float, float), s, 0x198, 0x100)(VTHIS(s, 0x198, 0x100), r, g, b, a); }
static inline void SetFlags(char* s, int f) { VFN(void, (char*, int), s, 0x198, 0x190)(VTHIS(s, 0x198, 0x190), f); }
static inline void Show(char* s) { VFN(void, (char*), s, 0x198, 0x1a0)(VTHIS(s, 0x198, 0x1a0)); }
static inline void Hide(char* s) { VFN(void, (char*), s, 0x198, 0x1b0)(VTHIS(s, 0x198, 0x1b0)); }
static inline float Width(char* s) { return VFN(float, (char*), s, 0x198, 0x208)(VTHIS(s, 0x198, 0x208)); }
#define M(r, i) (p + 0x1615c + ((r) * 10 + (i)) * 0x19c)

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=0,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x0,0x923200f0=0,0x92310020=0,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f000000,0x9201a1dc=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x0,0x9201a1dc=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3f800000,0x9201a1dc=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0,0x80404EDC=0x92320000,0x80399460=0x80,0x923200f0=1,0x92310020=5,0x9201a1d8=0x3d4ccccd,0x9201a1dc=0x3f666666
// Level list layout: 10 rows of four sprites (two frames, two labels). Row i is placed by its
// width * i + 240 and a y base (36 when the level is flagged, else 0); the first `n` rows of
// each pair show one sprite, the rest the other.
extern "C" void fn_8004B2FC(char* p) {
    char* g = lbl_80404F64;
    float base;
    if (((F(U32, lbl_80399440, 0x20 + F(S32, F(GP(char), g, 0x3a0), 4) * 0x34) & 0x80) && F(S32, lbl_80404EDC, 0xf0) != 0)
        || F(S32, F(GP(char), g, 0x3a0), 0x20) == 5)
        base = 36.0f;
    else
        base = 0.0f;
    // rows of sprites at +0x1615c: B, A, C, D
    for (int i = 0; i < 10; i++) {
        Init(M(1, i), 0x25, 0, 1, 1);
        Reset(M(1, i));
        float y = base + 100.0f;
        SetPos(M(1, i), Width(M(1, i)) * (float)i + 240.0f, y);
        SetPos(M(0, i), Width(M(0, i)) * (float)i + 240.0f, y);
        y = base + 130.0f;
        SetPos(M(2, i), Width(M(2, i)) * (float)i + 240.0f, y);
        SetPos(M(3, i), Width(M(3, i)) * (float)i + 240.0f, y);
        SetColor(M(1, i), 1.0f, 1.0f, 1.0f, 1.0f);
        SetFlags(M(1, i), 0x6000);
        Hide(M(1, i));
        Init(M(0, i), 0x24, 0, 1, 1);
        Reset(M(0, i));
        SetColor(M(0, i), 1.0f, 1.0f, 1.0f, 1.0f);
        SetFlags(M(0, i), 0x6000);
        Hide(M(0, i));
        float f = F(F32, p + 0x20000, -0x5e28);
        if (i < (int)(f * 10.0f + 0.5f) && f > 0.0f) Show(M(1, i));
        else Show(M(0, i));
        Init(M(2, i), 0x25, 0, 1, 1);
        Reset(M(2, i));
        SetColor(M(2, i), 1.0f, 1.0f, 1.0f, 1.0f);
        SetFlags(M(2, i), 0x6000);
        Hide(M(2, i));
        Init(M(3, i), 0x24, 0, 1, 1);
        Reset(M(3, i));
        SetColor(M(3, i), 1.0f, 1.0f, 1.0f, 1.0f);
        SetFlags(M(3, i), 0x6000);
        Hide(M(3, i));
        f = F(F32, p + 0x20000, -0x5e24);
        if (i < (int)(f * 10.0f + 0.5f) && f > 0.0f) Show(M(2, i));
        else Show(M(3, i));
    }
}
