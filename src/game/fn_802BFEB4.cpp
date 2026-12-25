#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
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
extern GP(char) lbl_804058EC;               // range table
int fn_802B874C(void);
int fn_802B871C(void);
int fn_802B8728(void);
Range* fn_802C15D8(char*, int);          // range containing id
}
// Texture slot for id (honours the redirect when active).
static inline Tex* GetTex(int id)
{
    char* table = lbl_804058EC;
    if (fn_802B874C()) {
        fn_802B871C();
        if (id == fn_802B8728()) id = fn_802B871C();
    }
    Range* r = fn_802C15D8(table, id);
    if (!r) return 0;
    return r->Get(id);
}
extern "C" int lbl_804060C0;
// Set the filter mode of texture id (min/mag filters from mode, mip levels and palette flag).
extern "C" void fn_802BFEB4(unsigned short id, int mode, int force)
{
    Tex* t = GetTex(id);
    int locked = lbl_804060C0 & 4;
    if (locked) return;
    if (!force && mode == t->filter) return;
    t->filter = mode;
    t->aniso = locked;
    t->owned |= 8;
    switch (mode) {
    case 0:
        t->minFilter = mode; t->magFilter = mode; t->w38 = mode;
        break;
    case 1:
        t->minFilter = mode; t->magFilter = mode; t->w38 = 0;
        break;
    case 2:
        if (t->levels) {
            t->minFilter = mode; t->magFilter = 1; t->w38 = 0;
        } else {
            t->minFilter = 0; t->magFilter = 0; t->w38 = 0;
        }
        break;
    case 3:
        if (!t->levels) {
            t->minFilter = 0; t->magFilter = 0; t->w38 = 0;
        } else {
            if (t->flagsA0 & 2) { t->minFilter = 2; t->magFilter = 0; t->w38 = 0; }
            else { t->minFilter = 4; t->magFilter = 0; t->w38 = 0; }
        }
        break;
    case 4:
        if (!t->levels) {
            t->minFilter = 1; t->magFilter = 1; t->w38 = 0;
        } else {
            t->minFilter = 3; t->magFilter = 1; t->w38 = 0;
        }
        break;
    case 5:
        if (!t->levels) {
            t->minFilter = 1; t->magFilter = 1; t->w38 = 0;
        } else if (t->flagsA0 & 2) {
            t->minFilter = 3; t->magFilter = 1; t->w38 = 0;
        } else {
            t->minFilter = mode; t->magFilter = 1; t->w38 = 1; t->aniso = 1;
        }
        break;
    }
}
