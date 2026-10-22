// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x80406424=0x41200000,0x92000020=0x41200000,0x9200001c=0xbf000000
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=1,0x9200001c=0x3f000000,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0x3e800000,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0xbf000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0x4b800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0x4f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern F32 lbl_8040641C[];               // values by index
extern F32 lbl_803D5278[];             // frame time
extern char lbl_8035E1D8[], lbl_8035E1E4[];     // formats
int fn_8018E650(char*, const char*, ...);   // out a1=4   sprintf
}
struct Text {
    char pad[0x198];
    VS6(a)
    virtual void Refresh();                              // 6
    VS8(b) VS4(c)
    virtual void SetPos(float x, float y);               // 19
    VS3(d)
    virtual void SetScale(float x, float y);             // 23
    VS3(e)
    virtual void SetAnchor(float x, float y);            // 27
    VS5(f)
    virtual void SetColour(U32 c);                       // 33
    VS8(g) VS8(h) VS8(i) VS3(j)
    virtual void Init(int a, int b, int c, int d);       // 61
    VS8(k) VS8(l) VS8(m) VS8(n) VS8(o)
    virtual void SetText(const char* s);                 // 102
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
static inline U32 Rotl(U32 x, int n) { return (x << n) | (x >> (32 - n)); }
// The compiler's float -> unsigned conversion.
static inline U32 ToU32(float c)
{
    if (OGe(c, 2147483648.0f)) return (U32)Trunc(c - 2147483648.0f) ^ 0x80000000u;
    return (U32)Trunc(c);
}
// Per-frame update of a floating value label (see fn_800EF94C): when the table value changed a 0.5 s pulse
// starts; the text is rebuilt; during the pulse the colour is blended towards white by 2 * time left (each channel
// averaged with the amount, alpha reduced by it) and the height scale grows by the same amount; otherwise the
// plain colour and scale are set. The widget is refreshed.
extern "C" void fn_800EFC1C(char* o)
{
    char buf[0x20];
    S32 idx = F(S32, o, 0x14);
    float v = lbl_8040641C[idx];
    if (!(OLe(F(F32, o, 0x20), v) && OGe(F(F32, o, 0x20), v))) {
        F(F32, o, 0x1c) = 0.5f;
        F(F32, o, 0x20) = lbl_8040641C[idx];
    }
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x10) > 1)
        fn_8018E650(buf, lbl_8035E1D8, Trunc(lbl_8040641C[F(S32, o, 0x14)]));
    else
        fn_8018E650(buf, lbl_8035E1E4, Trunc(lbl_8040641C[F(S32, o, 0x14)]), F(S32, o, 0x18));
    float t = F(F32, o, 0x1c);
    if (!OLe(t, 0.0f)) {
        t = t - lbl_803D5278[0];
        float g = t + t;
        F(F32, o, 0x1c) = t;
        float sy = F(F32, o, 0x24) + g;
        U32 k = ToU32(g * 255.0f);
        U32 col = F(U32, o, 0x28);
        U32 r = (col >> 24) + k;
        U32 gr = ((col >> 16) & 0xff) + k;
        U32 b = (col >> 8) + k;
        U32 c = (Rotl(r, 23) & 0xff000000u) | (Rotl(gr, 15) & 0xffff0000u) | (Rotl(b, 7) & 0xffffff00u) | (0xff - k);
        F(GP(Text), o, 0x10)->SetColour(c);
        F(GP(Text), o, 0x10)->SetScale(F(F32, o, 0x24), sy);
    } else {
        F(GP(Text), o, 0x10)->SetColour(F(U32, o, 0x28));
        F(GP(Text), o, 0x10)->SetScale(F(F32, o, 0x24), F(F32, o, 0x24));
    }
    F(GP(Text), o, 0x10)->SetText(buf);
    F(GP(Text), o, 0x10)->Refresh();
}
