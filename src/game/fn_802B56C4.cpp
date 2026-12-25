#include "port/types.h"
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
extern GP(Render) gGfxContext;
extern Color lbl_804058C4;
extern Line lbl_803DA6B4[];
Shader* fn_802BCDF0(Render*, Key*, int, int);
void RenderState__Change(int, int);
int fn_802B1F64(float);
void GXCallDisplayList(Shader*, int);
void Gfx__SetMaterialChannel(Render*, int, Color*);
void GXSetLineWidth(int, int);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int, int);
void GXBegin(int, int, unsigned short);
void RenderState__SetDefaults(void);
}
inline void Render::Set(Shader* s)
{
    if (!locked && cur != s) {
        GXCallDisplayList(s, s->size);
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
extern "C" int fn_802B56C4(void)
{
    if (lbl_804058BC) {
        if (!lbl_804058C0) {
            Key k;
            k.textured = 0;
            lbl_804058C0 = fn_802BCDF0(gGfxContext, &k, 0, 0);
        }
        RenderState__Change(2, 2);
        RenderState__Change(0x1e, fn_802B1F64(1.0f));
        gGfxContext->Set(lbl_804058C0);
        Gfx__SetMaterialChannel(gGfxContext, 1, &lbl_804058C4);
        GXSetLineWidth(0xc, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xb, 1);
        GXBegin(0xa8, 0, lbl_804058BC * 2);
        for (U32 i = 0; i < lbl_804058BC; i++) {
            Line* l = &lbl_803DA6B4[i];
            Position(l->a.x, l->a.y, l->a.z);
            Color4(l->c.r, l->c.g, l->c.b, l->c.a);
            Position(l->b.x, l->b.y, l->b.z);
            Color4(l->c.r, l->c.g, l->c.b, l->c.a);
        }
        RenderState__SetDefaults();
        lbl_804058BC = 0;
    }
}
