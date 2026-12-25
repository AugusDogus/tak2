#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802B1C34=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
union Pipe { U8 u8; U16 u16; F32 f32; U32 u32; };
#ifdef TAK2_HOST
#define FIFO (*(volatile Pipe*)0xCC008000)
#else
extern "C" volatile Pipe GXWGFifo[];   // write-gather pipe, 0xCC008000 (address given by the linker script)
#define FIFO GXWGFifo[0]
#endif
static inline void Position1x16(U16 i) { FIFO.u16 = i; }
static inline void Normal1x16(U16 i) { FIFO.u16 = i; }
static inline void Color1x16(U16 i) { FIFO.u16 = i; }
static inline void TexCoord1x16(U16 i) { FIFO.u16 = i; }
struct Color { U8 r, g, b, a; };
struct VArray { S32 enabled; char pad[0x18]; };
struct Layer { U16 id; U8 op, b3, b4, b5, b6, flags; char pad[0x20]; };
struct Key { S32 x0; U8 count, pad5; Layer l[6]; };
struct TevState { char dl[0xb14]; S32 dlSize; };
struct Render { char pad[0x10]; GP(TevState) cur; char pad14[0xc]; S32 locked;
    void Load(TevState* t);
};
extern "C" {
extern VArray lbl_803A9518;              // colours
extern VArray lbl_803A9534;              // normals
extern VArray lbl_803A9550[];            // texture coordinates
extern S32 lbl_80406060;                 // light mask
extern GP(Render) lbl_804058E4;
extern S32 lbl_803A9588[];               // GX primitive per kind
int fn_802B24C4(int, int);               // texture unit parameter
TevState* fn_802BCDF0(Render*, Key*, int, int);
void fn_802B1920(int, int);              // set render state
void fn_8031F520(void);                  // GXClearVtxDesc
void fn_8031EC98(int, int);              // GXSetVtxDesc
int fn_802B1C34(int);                    // render state value
void fn_802B209C(Color*, unsigned);
void fn_802BD6CC(Render*, int, Color*);  // material colour
void fn_8032013C(void);
void fn_802BFDA8(U16, int, int, int);    // texture wrap
void fn_802BFEB4(U16, int, int);         // texture filter
int fn_802C00C0(U16, int, int);          // bind texture
void fn_80323820(TevState*, int);        // GXCallDisplayList
void fn_80320980(int, int, U16);         // GXBegin
}
inline void Render::Load(TevState* t)
{
    if (!locked && cur != t) {
        fn_80323820(t, t->dlSize);
        cur = t;
    }
}
// Draw count vertices from first with the current vertex arrays (indexed, 16-bit indices).
extern "C" void fn_802B8FE0(int prim, int first, int count)
{
    int mask = 0;
    Key key;
    key.count = 0;
    int i;
    for (i = 0; i <= 1; i++) {
        int on = fn_802B24C4(i, 0);
        if (lbl_803A9550[i].enabled && on == 1) {
            key.count++;
            key.l[i].id = fn_802B24C4(i, 1);
            key.l[i].op = fn_802B24C4(i, 2);
            key.l[i].flags = 0;
        }
    }
    TevState* tev = fn_802BCDF0(lbl_804058E4, &key, 0, 0);
    int mode = 0;
    fn_802B1920(2, 2);
    fn_8031F520();
    fn_8031EC98(9, 3);
    if (fn_802B1C34(0x17) == 1 && lbl_80406060 && lbl_803A9534.enabled) mode = 2;
    Color c;
    if (lbl_803A9518.enabled) {
        fn_8031EC98(0xb, 3);
        mask |= 1;
        c.r = 0xff; c.g = 0xff; c.b = 0xff; c.a = 0xff;
        mode |= 1;
    } else {
        Color t;
        fn_802B209C(&t, fn_802B1C34(0x16));
        c.r = t.r; c.g = t.g; c.b = t.b; c.a = t.a;
    }
    fn_802BD6CC(lbl_804058E4, mode, &c);
    if (lbl_803A9534.enabled) {
        mask |= 2;
        fn_8031EC98(0xa, 3);
    }
    for (i = 0; i <= 1; i++) {
        int on = fn_802B24C4(i, 0);
        if (lbl_803A9550[i].enabled && on == 1) {
            fn_8031EC98(i + 0xd, 3);
            mask |= 4 << i;
        }
    }
    fn_8032013C();
    int unit;
    for (i = 0, unit = 0; i <= 1; i++) {
        int on = fn_802B24C4(i, 0);
        if (lbl_803A9550[i].enabled && on == 1) {
            U16 tex = fn_802B24C4(i, 1);
            U16 s = fn_802B24C4(i, 3);
            U16 t = fn_802B24C4(i, 4);
            fn_802BFDA8(tex, s, t, 0);
            U16 f = fn_802B24C4(i, 5);
            fn_802BFEB4(tex, f, 0);
            unit = fn_802C00C0(tex, unit, i);
        }
    }
    Render* r = lbl_804058E4;
    if (!r->locked && r->cur != tev) {
        fn_80323820(tev, tev->dlSize);
        r->cur = tev;
    }
    fn_80320980(lbl_803A9588[prim], 0, count);
    switch (mask) {
    case 0:
        for (int i = first; i < count + first; i++) {
            Position1x16(i);
        }
        break;
    case 1:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Color1x16(i);
        }
        break;
    case 2:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Normal1x16(i);
        }
        break;
    case 3:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Normal1x16(i); Color1x16(i);
        }
        break;
    case 4:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); TexCoord1x16(i);
        }
        break;
    case 5:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Color1x16(i); TexCoord1x16(i);
        }
        break;
    case 6:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Normal1x16(i); TexCoord1x16(i);
        }
        break;
    case 7:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Normal1x16(i); Color1x16(i); TexCoord1x16(i);
        }
        break;
    case 12:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); TexCoord1x16(i); TexCoord1x16(i);
        }
        break;
    case 13:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Color1x16(i); TexCoord1x16(i); TexCoord1x16(i);
        }
        break;
    case 14:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Normal1x16(i); TexCoord1x16(i); TexCoord1x16(i);
        }
        break;
    case 15:
        for (int i = first; i < count + first; i++) {
            Position1x16(i); Normal1x16(i); Color1x16(i); TexCoord1x16(i); TexCoord1x16(i);
        }
        break;
    }
    fn_8032013C();
}
