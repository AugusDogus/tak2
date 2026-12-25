#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x804058bc=3,0x804058c0=0,0x804058e4=0x92000000,0x92000020=0,0x92000010=0x92100000 PPC_RET=fn_802BCDF0=0x92200000
// ppcdiff-run: PPC_POKE=0x804058bc=2,0x804058c0=0x92200000,0x804058e4=0x92000000,0x92000020=0,0x92000010=0x92200000
// ppcdiff-run: PPC_POKE=0x804058bc=1,0x804058c0=0x92200000,0x804058e4=0x92000000,0x92000020=1,0x92000010=0x92100000
// ppcdiff-run: PPC_POKE=0x804058bc=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Color { U8 r, g, b, a; };
struct Vec { F32 x, y, z; };
struct Line { Vec a, b; Color c; };
struct Key { S32 x0; U8 textured; U8 pad5[0x2b]; };
struct Shader { char pad[0xb14]; S32 size; };
struct Render {
    char pad[0x10]; GP(Shader) cur; char pad2[0x20 - 0x14]; S32 locked;
    void Set(Shader* s);
};
extern "C" {
extern U32 lbl_804058BC;
extern GP(Shader) lbl_804058C0;
extern GP(Render) lbl_804058E4;
extern Color lbl_804058C4;
extern Line lbl_803DA6B4[];
Shader* fn_802BCDF0(Render*, Key*, int, int);
void fn_802B1920(int, int);
int fn_802B1F64(float);
void fn_80323820(Shader*, int);
void fn_802BD6CC(Render*, int, Color*);
void fn_80320AD8(int, int);
void fn_8031F520(void);
void fn_8031EC98(int, int);
void fn_80320980(int, int, unsigned short);
void fn_802B1D78(void);
}
inline void Render::Set(Shader* s)
{
    if (!locked && cur != s) {
        fn_80323820(s, s->size);
        cur = s;
    }
}
union Pipe { U8 u8; F32 f32; };
#ifdef TAK2_HOST
#define FIFO (*(volatile Pipe*)0xCC008000)
#else
extern "C" volatile Pipe GXWGFifo[];   // write-gather pipe, 0xCC008000 (address given by the linker script)
#define FIFO GXWGFifo[0]
#endif
static inline void Position(F32 x, F32 y, F32 z) { FIFO.f32 = x; FIFO.f32 = y; FIFO.f32 = z; }
static inline void Color4(U8 r, U8 g, U8 b, U8 a) { FIFO.u8 = r; FIFO.u8 = g; FIFO.u8 = b; FIFO.u8 = a; }
// Draw the queued debug lines and empty the queue.
extern "C" void fn_802B56C4(void)
{
    if (lbl_804058BC) {
        if (!lbl_804058C0) {
            Key k;
            k.textured = 0;
            lbl_804058C0 = fn_802BCDF0(lbl_804058E4, &k, 0, 0);
        }
        fn_802B1920(2, 2);
        fn_802B1920(0x1e, fn_802B1F64(1.0f));
        lbl_804058E4->Set(lbl_804058C0);
        fn_802BD6CC(lbl_804058E4, 1, &lbl_804058C4);
        fn_80320AD8(0xc, 0);
        fn_8031F520();
        fn_8031EC98(9, 1);
        fn_8031EC98(0xb, 1);
        fn_80320980(0xa8, 0, lbl_804058BC * 2);
        for (U32 i = 0; i < lbl_804058BC; i++) {
            Line* l = &lbl_803DA6B4[i];
            Position(l->a.x, l->a.y, l->a.z);
            Color4(l->c.r, l->c.g, l->c.b, l->c.a);
            Position(l->b.x, l->b.y, l->b.z);
            Color4(l->c.r, l->c.g, l->c.b, l->c.a);
        }
        fn_802B1D78();
        lbl_804058BC = 0;
    }
}
