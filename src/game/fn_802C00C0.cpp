#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802B8728=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802C15D8=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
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
    GP(char) texObj[8];                     // +0x3c per texture unit
    S32 region[8];                       // +0x5c
    S32 map[8];                          // +0x7c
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
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_804060C0;
extern GP(Tex) lbl_803DAFA0[];              // texture bound per unit
void fn_802C0538(Tex*);                  // release GX objects
void fn_802C06E0(Tex*, int, int);        // build GX object for a unit
void fn_80323820(char*, int);            // GXLoadTexObj
}
// Bind texture id to unit (map); returns the next free unit (two units for a paletted one).
extern "C" int fn_802C00C0(unsigned short id, int unit, int map)
{
    Tex* t = GetTex(id);
    unsigned short fl;
    if (lbl_804060C0 & 1) {
        fl = t->owned;
        unit++;
    } else {
        unsigned short f = t->owned;
        if (lbl_803DAFA0[unit] == t && !(f & 8) && t->map[unit] == map) {
            int r = unit + 1;
            if (f & 4) r = unit + 2;
            return r;
        }
        if ((f & 8) || t->map[unit] != map) {
            fn_802C0538(t);
            t->owned &= 0xfff7;
        }
        if (!t->texObj[unit]) fn_802C06E0(t, unit, map);
        lbl_803DAFA0[unit] = t;
        t->map[unit] = map;
        fn_80323820(t->texObj[unit], t->region[unit]);
        unit++;
        fl = t->owned;
    }
    if (fl & 4) unit++;
    return unit;
}
