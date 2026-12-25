#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a4=0
struct Mip { S32 pad; GP(Mip) next; };
struct TexDesc {
    U32 format;                     // +0x00 (bits 3..5 class, 0..2 variant, 0x8000 flag)
    GP(Mip) mips;                           // +0x04
    S32 pad08;
    GP(char) data;                          // +0x0c
    U16 width, height;        // +0x10
    char pad14[0x1c - 0x14];
    GP(char) tlut;                          // +0x1c
    char pad20[0x28 - 0x20];
    char name[0x20];                     // +0x28
};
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
    unsigned char b24, b25, filter, levels;   // +0x24
    char pad28[0x9c - 0x28];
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
extern GP(char) lbl_804058EC;               // range table
int fn_802B874C(void);
int fn_802B871C(void);
int fn_802B8728(void);
Range* fn_802C15D8(char*, int);   // range containing id
void fn_802BF49C(unsigned short, int);
int GXGetTexBufferSize(unsigned short, unsigned short, int, int, int);
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_802BFDA8(unsigned short, int, int, int);
void fn_802BFEB4(unsigned short, int, int);
int fn_802B8740(void);
char* fn_802B8734(void);
int fn_80191110(const char*, const char*);
void fn_802B8758(unsigned short);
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
// Create texture id from descriptor d (allocate its own image/palette when alloc is set).
extern "C" int fn_802BF5E4(unsigned short id, int skip, TexDesc* d, int alloc)
{
    Mip* mips = d->mips;
    if (skip) return 1;
    Tex* t = GetTex(id);
    t->owned = 0;
    fn_802BF49C(id, 2);
    t->width = d->width;
    t->height = d->height;
    switch (d->format & 0x38) {
    case 0x00:
        switch (d->format & 7) {
        case 5: t->gxFormat = 0xe; break;
        case 4: break;
        case 3: break;
        case 2: t->gxFormat = 4; break;
        case 1: break;
        case 0: break;
        }
        break;
    case 0x18:
        switch (d->format & 7) {
        case 0: break;
        case 1: break;
        case 2: t->gxFormat = 5; break;
        case 4:
            if (d->format & 0x8000) { t->gxFormat = 0xe; t->tlutFormat = 1; }
            else t->gxFormat = 6;
            break;
        }
        break;
    case 0x08:
    case 0x28:
        switch (d->format & 7) {
        case 2: t->gxFormat = 0xa; break;
        case 1: t->gxFormat = 9; t->tlutFormat = 9; t->w1c = 0; break;
        case 0: t->gxFormat = 8; t->tlutFormat = 8; t->w1c = 0; break;
        }
        break;
    case 0x10:
        switch (d->format & 7) {
        case 2: t->gxFormat = 3; break;
        case 1: t->gxFormat = 2; break;
        case 0: break;
        }
        break;
    }
    t->imageSize = GXGetTexBufferSize(d->width, d->height, t->gxFormat, 0, 0);
    if (alloc) {
        t->image = fn_801BA0CC(t->imageSize, 0x20);
        if (t->image) t->owned |= 1;
    } else {
        t->image = d->data;
    }
    if ((d->format & 0x38) == 0x08 || (d->format & 0x38) == 0x28) {
        int n;
        t->flagsA0 |= 2;
        if (t->gxFormat == 8) { t->tlutEntries = 1; n = 0x10; }
        else { t->tlutEntries = 0x10; n = 0x100; }
        t->tlutSize = n * 2;
        if (alloc) {
            t->tlut = fn_801BA0CC(t->tlutSize, 0x20);
            if (t->tlut) t->owned |= 2;
        } else {
            t->tlut = d->tlut;
        }
        if ((d->format & 0x38) == 0x28) t->tlutKind = 0;
        else if (d->format & 0x8000) { t->tlutKind = 1; t->owned |= 4; }
        else t->tlutKind = 2;
    } else if (d->format & 0x8000) {
        t->owned |= 4;
    }
    t->b24 = 0; t->b25 = 0;
    int none = 0;
    fn_802BFDA8(id, 0, 0, 1);
    t->filter = 1; t->levels = none;
    while (mips) { mips = mips->next; t->filter = 5; t->levels++; }
    fn_802BFEB4(id, t->filter, 1);
    t->owned |= 8;
    if (fn_802B8740() && fn_80191110(d->name, fn_802B8734())) fn_802B8758(id);
    return 1;
}
