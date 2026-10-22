#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802B1C34=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Color { unsigned char r, g, b, a; };
struct VArray { S32 enabled; char pad[0x18]; };   // 0x1c
struct Target { char pad[0xb14]; S32 xb14; };
struct Render { char pad[0x10]; GP(Target) cur; char pad14[0xc]; S32 locked; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern VArray lbl_803A9518;              // colours
extern VArray lbl_803A9534;              // normals
extern VArray lbl_803A9550[];            // texture coordinates
extern S32 lbl_80406060;
extern GP(Render) lbl_804058E4;
extern S32 lbl_803A9588[];               // GX primitive per kind
int fn_802B24C4(int, int);               // texture unit parameter
Target* fn_802BCDF0(Render*, char*, int, int);   // select render target
void fn_802B1920(int, int);              // set render state
void fn_8031F520(void);                  // GXClearVtxDesc
void fn_8031EC98(int, int);              // GXSetVtxDesc
int fn_802B1C34(int);                    // render state value
void fn_802B209C(Color*, unsigned);      // unpack colour  // out a1=1
void fn_802BD6CC(Render*, int, Color*);  // material colour  // in a3=1
void fn_8032013C(void);                  // GXFlush
void fn_802BFDA8(unsigned short, int, int, int);   // texture wrap
void fn_802BFEB4(unsigned short, int, int);        // texture filter
int fn_802C00C0(unsigned short, int, int);         // bind texture
void fn_80323820(Target*, int);
void fn_80320980(int, int, unsigned short);        // GXBegin
}
// Each vertex sends its index once per enabled attribute (position + n others).
static inline void Indices(int first, int count, int n)
{
    volatile U16* fifo = (volatile U16*)0xCC008000;
    for (int v = first; v < first + count; v++)
        for (int k = 0; k < n; k++) *fifo = (unsigned short)v;
}
// Draw count vertices from first with the current vertex arrays (indexed, 16-bit indices).
extern "C" void fn_802B8FE0(int prim, int first, int count)
{
    char st[0x58];                       // texture unit state for the target: count at +4, units 0x28 apart
    st[4] = 0;
    for (int i = 0; i <= 1; i++) {
        int on = fn_802B24C4(i, 0);
        if (lbl_803A9550[i].enabled && on == 1) {
            st[4]++;
            F(unsigned short, st, 6 + i * 0x28) = fn_802B24C4(i, 1);
            F(unsigned char, st, 8 + i * 0x28) = fn_802B24C4(i, 2);
            F(unsigned char, st, 0xd + i * 0x28) = 0;
        }
    }
    Target* tgt = fn_802BCDF0(lbl_804058E4, st, 0, 0);
    int mask = 0;
    int colorMode = 0;
    fn_802B1920(2, 2);
    fn_8031F520();
    fn_8031EC98(9, 3);
    if (fn_802B1C34(0x17) == 1 && lbl_80406060 && lbl_803A9534.enabled) colorMode = 2;
    Color c;
    if (lbl_803A9518.enabled) {
        fn_8031EC98(0xb, 3);
        mask |= 1;
        c.r = 0xff;
        c.a = 0xff;
        c.g = 0xff;
        c.b = 0xff;
        colorMode |= 1;
    } else {
        Color t;
        fn_802B209C(&t, fn_802B1C34(0x16));
        c.r = t.r;
        c.g = t.g;
        c.b = t.b;
        c.a = t.a;
    }
    fn_802BD6CC(lbl_804058E4, colorMode, &c);
    if (lbl_803A9534.enabled) {
        mask |= 2;
        fn_8031EC98(0xa, 3);
    }
    for (int i = 0; i <= 1; i++) {
        int on = fn_802B24C4(i, 0);
        if (lbl_803A9550[i].enabled && on == 1) {
            fn_8031EC98(i + 0xd, 3);
            mask |= 4 << i;
        }
    }
    fn_8032013C();
    int last = 0;
    for (int i = 0; i <= 1; i++) {
        int on = fn_802B24C4(i, 0);
        if (lbl_803A9550[i].enabled && on == 1) {
            unsigned short tex = fn_802B24C4(i, 1);
            unsigned short s = fn_802B24C4(i, 3);
            unsigned short t = fn_802B24C4(i, 4);
            fn_802BFDA8(tex, s, t, 0);
            fn_802BFEB4(tex, (unsigned short)fn_802B24C4(i, 5), 0);
            last = fn_802C00C0(tex, last, i);
        }
    }
    Render* r = lbl_804058E4;
    if (!r->locked && r->cur != tgt) {
        fn_80323820(tgt, tgt->xb14);
        r->cur = tgt;
    }
    fn_80320980(lbl_803A9588[prim], 0, count);
    switch (mask) {                      // (masks 8..11, texture 1 without 0, send nothing)
    case 0: Indices(first, count, 1); break;
    case 1: case 2: case 4: Indices(first, count, 2); break;
    case 3: case 5: case 6: case 0xc: Indices(first, count, 3); break;
    case 7: case 0xd: case 0xe: Indices(first, count, 4); break;
    case 0xf: Indices(first, count, 5); break;
    }
    fn_8032013C();
}
