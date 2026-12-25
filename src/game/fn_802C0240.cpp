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
    S32 minFilter, magFilter, w38;       // +0x30
    char pad3c[0x9c - 0x3c];
    U16 width, height;        // +0x9c
    U16 flagsA0;              // +0xa0
    U16 owned;                // +0xa2
    unsigned char aniso;                 // +0xa4
    char pada5[3];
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
// Texture flag word at +0xa2, bit 2.
extern "C" int TexBind__IsPaletteAllocated(int id)
{
    return (GetTex(id)->owned >> 2) & 1;
}
