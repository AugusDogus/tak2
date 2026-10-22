// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a2=1
// ppcdiff-run: --sane PPC_ARGS=a2=3,a3=-20,a4=100
// ppcdiff-run: --sane PPC_ARGS=a2=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8040641C[];               // values by index
extern char lbl_8036A1F8[];              // vtable
extern char lbl_8034E610[];              // "%d"-style format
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
// Constructor of a value label with an icon gap (o; sibling of fn_800EF94C): a centred text widget showing the table
// value of `idx`, placed 37 to the right of x, with the given colour and scale; the label keeps its position, the
// index, the value, the scale and the colour. Returns o.
extern "C" char* fn_800EF2BC(char* o, int idx, int x, int y, float scale, U32 colour)
{
    char buf[0x20];
    F(GP(char), o, 0xc) = lbl_8036A1F8;
    F(S32, o, 8) = 0;
    F(S32, o, 0) = 0;
    fn_8018E650(buf, lbl_8034E610, Trunc(lbl_8040641C[idx]));
    F(S32, o, 0) = 0;
    F(GP(char), o, 0x20) = fn_802D6D08(fn_801BB8D8(0x1ec));
    F(GP(Text), o, 0x20)->Init(1, 0xff, 2, 2);
    F(GP(Text), o, 0x20)->SetColour(colour);
    F(GP(Text), o, 0x20)->SetScale(scale, scale);
    F(GP(Text), o, 0x20)->SetAnchor(0.5f, 0.5f);
    F(GP(Text), o, 0x20)->SetPos((float)x + 32.0f + 5.0f, (float)y);
    F(GP(Text), o, 0x20)->SetText(buf);
    F(GP(Text), o, 0x20)->Refresh();
    F(S32, o, 0x14) = x;
    F(S32, o, 0x18) = y;
    F(S32, o, 0x24) = idx;
    fn_800EDED0(o);
    F(F32, o, 0x28) = 0.0f;
    F(F32, o, 0x2c) = lbl_8040641C[F(S32, o, 0x24)];
    F(U32, o, 0x34) = colour;
    F(F32, o, 0x30) = scale;
    return o;
}
