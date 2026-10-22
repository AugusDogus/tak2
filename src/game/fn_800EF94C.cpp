// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=2
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=1
// ppcdiff-run: --sane PPC_ARGS=a2=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) const lbl_80404F64;
extern F32 lbl_8040641C[];               // values by index
extern char lbl_8036A220[];              // vtable
extern char lbl_8035E1D8[], lbl_8035E1E4[];     // formats
void fn_800EDED0(char*);
int fn_8018E650(char*, const char*, ...);   // out a1=4   sprintf
void* fn_801BB8D8(int);                  // new
char* fn_802D6D08(void*);                // text widget constructor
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
// Constructor of a floating score/value label (o): a text widget is created showing the table value of `idx`
// (with `extra` appended in single-player levels), with the given colour, scale and screen position; the label
// keeps idx, extra, the value, the scale and the colour. Returns o.
extern "C" char* fn_800EF94C(char* o, int idx, int x, int y, float scale, U32 colour, int extra)
{
    char buf[0x20];
    F(S32, o, 0) = 0;
    F(GP(char), o, 0xc) = lbl_8036A220;
    F(S32, o, 8) = 0;
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x10) > 1)
        fn_8018E650(buf, lbl_8035E1D8, Trunc(lbl_8040641C[idx]));
    else
        fn_8018E650(buf, lbl_8035E1E4, Trunc(lbl_8040641C[idx]), extra);
    F(S32, o, 0) = 0;
    F(GP(char), o, 0x10) = fn_802D6D08(fn_801BB8D8(0x1ec));
    F(GP(Text), o, 0x10)->Init(1, 0xff, 2, 2);
    F(GP(Text), o, 0x10)->SetColour(colour);
    F(GP(Text), o, 0x10)->SetScale(scale, scale);
    F(GP(Text), o, 0x10)->SetAnchor(0.0f, 0.5f);
    F(GP(Text), o, 0x10)->SetPos((float)x, (float)y);
    F(GP(Text), o, 0x10)->SetText(buf);
    F(GP(Text), o, 0x10)->Refresh();
    fn_800EDED0(o);
    F(S32, o, 0x14) = idx;
    F(S32, o, 0x18) = extra;
    F(F32, o, 0x1c) = 0.0f;
    F(F32, o, 0x20) = lbl_8040641C[idx];
    F(U32, o, 0x28) = colour;
    F(F32, o, 0x24) = scale;
    return o;
}
