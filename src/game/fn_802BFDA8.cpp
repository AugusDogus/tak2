#include "port/types.h"
struct Tex {
    GP(char) image;                         // +0x00
    GP(char) tlut;                          // +0x04
    S32 imageSize;                       // +0x08
    S32 tlutSize;                        // +0x0c
    S32 gxFormat;                        // +0x10
    S32 tlutFormat;                      // +0x14
    S32 tlutKind;                        // +0x18
    S32 w1c;                             // +0x1c
    S32 tlutEntries;                     // +0x20
    unsigned char wrapS, wrapT, filter, levels;   // +0x24
    S32 clampS, clampT;                  // +0x28
    char pad30[0x9c - 0x30];
    U16 width, height;        // +0x9c
    U16 flagsA0;              // +0xa0
    U16 owned;                // +0xa2
    char pada4[4];
};
struct Range {
    U16 start, size;
    GP(Tex) slots;
    Tex* Get(int id) {
        if (!slots) return 0;
        return slots + (id - start);
    }
};
extern "C" {
extern GP(char) gGfxState244;               // range table
int fn_802B874C(void);
int fn_802B871C(void);
int fn_802B8728(void);
Range* TexBind__FindBlock(char*, int);          // range containing id
}
// Texture slot for id (honours the redirect when active).
static inline Tex* GetTex(int id)
{
    char* table = gGfxState244;
    if (fn_802B874C()) {
        fn_802B871C();
        if (id == fn_802B8728()) id = fn_802B871C();
    }
    Range* r = TexBind__FindBlock(table, id);
    if (!r) return 0;
    return r->Get(id);
}
extern "C" int lbl_804060C0;
// Set the wrap modes of texture id (skipped when unchanged unless forced, or while locked).
extern "C" void fn_802BFDA8(unsigned short id, int s, int t, int force)
{
    Tex* x = GetTex(id);
    if (lbl_804060C0 & 2) return;
    if (!force && s == x->wrapS && t == x->wrapT) return;
    x->wrapS = s;
    x->wrapT = t;
    x->owned |= 8;
    if (s == 1) x->clampS = s;
    else x->clampS = 0;
    if (t == 1) x->clampT = t;
    else x->clampT = 0;
}
