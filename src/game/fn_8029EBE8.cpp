#include "port/types.h"
struct Color { U8 r, g, b, a; };
struct Quad { F32 v[12]; };                // 4 positions
struct QuadUV { F32 v[8]; };               // 4 texture coordinates
struct Sprite {
    GP(Sprite) next;                        // +0x00
    S32 x4;
    U32 flags;                      // +0x08: 0x20 one colour, 0x40 hidden, 0x80 drawn,
                                         //   0x100 tint rgb, 0x400 tint alpha, 0x800 additive
    S32 xc;
    U16 tex;                  // +0x10
    U16 x12;
    U16 layer;                // +0x14
    char pad16[6];
    U8 alpha;                 // +0x1c
    char pad1d[0x3b];
    GP(Quad) pos;                           // +0x58
    char pad5c[0x20];
    GP(QuadUV) uv;                          // +0x7c
    Color tint[4];            // +0x80
    GP(U32) colors;                    // +0x90
};
struct Pos { F32 x, y, z; };
struct UV { F32 u, v; };
struct Batch {
    char pad[0x18];
    GP(Sprite) sprites;                     // +0x18
    char pad1c[0x18];
    GP(Pos) pos;                           // +0x34 12 bytes per vertex
    GP(UV) uv;                            // +0x38 8 bytes per vertex
    GP(Color) col;                           // +0x3c 4 bytes per vertex
    S32 x40;
    S32 count;                           // +0x44 vertices written
};
struct Render;
extern "C" {
extern Batch lbl_803D6F84;
extern GP(Render) lbl_804058E4;
void fn_8029FC40(void);
void fn_8029FB80(void);                  // sort sprites by layer
void fn_802BA074(void);
void fn_802B23A0(int);
void fn_802BA2C4(int);                   // select matrix
void fn_802BA170(void);                  // push
void fn_802BA254(void);                  // pop
void fn_802B96B4(void);                  // identity
void fn_802B9D70(float, float, float, float, float, float);   // ortho
void fn_802B9B44(float, float, float);   // scale
void fn_802B9BC8(float, float, float);   // translate
void fn_802BD578(Render*, int);
void fn_802B1D78(void);
void fn_802B1920(int, int);              // set render state
void fn_802B8E6C(int, int, int, void*);
void fn_802B8F4C(int, int, int, void*);
void fn_802B8EDC(int, int, int, void*);
void fn_802B8D7C(int);
void fn_802B22BC(int, int, int, int, int, int, int);
void fn_802B1C4C(void);
void fn_802B1C94(void);
void fn_802B1C0C(int);
void fn_80198560(void*, int);            // flush data cache
void fn_802B8FE0(int, int, int);         // draw quads
}
static inline unsigned Scale(unsigned c, unsigned a)
{
    unsigned v = (c * a) >> 8;
    if (v > 0xff) v = 0xff;
    return v;
}
// Draw the visible 2D sprites, batched by texture and blend mode within a layer.
extern "C" void fn_8029EBE8(void)
{
    fn_8029FC40();
    if (!lbl_803D6F84.sprites) return;
    int visible = 0;
    int unsorted = 0;
    unsigned prev = 0;
    Sprite* p;
    for (p = lbl_803D6F84.sprites; p; p = p->next) {
        if (p->flags & 0x40) {
            p->flags |= 0x80;
        } else {
            p->flags &= ~0x80;
            visible++;
            if (p->layer < prev) unsorted = 1;
            prev = p->layer;
        }
    }
    if (!visible) return;
    if (unsorted) fn_8029FB80();
    fn_802BA074();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802B96B4();
    fn_802BA2C4(0);
    fn_802BA170();
    fn_802B9D70(-1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 1.0f);
    fn_802B96B4();
    fn_802BA2C4(1);
    fn_802BA170();
    fn_802B96B4();
    fn_802B9B44(2.0f, -2.0f, 1.0f);
    fn_802B9BC8(-0.5f, -0.5f, -1.0f);
    fn_802BD578(lbl_804058E4, 0xf);
    fn_802B1D78();
    fn_802B1920(4, 1);
    fn_802B1920(6, 0);
    fn_802B1920(0x15, 0xa);
    fn_802B1920(2, 2);
    fn_802B1920(9, 0);
    fn_802B8E6C(3, 1, 0, lbl_803D6F84.pos);
    fn_802B8F4C(2, 1, 0, lbl_803D6F84.uv);
    fn_802B8EDC(4, 0, 0, lbl_803D6F84.col);
    fn_802B8D7C(0);
    fn_802B8D7C(3);
    fn_802B8D7C(1);
    int n = lbl_803D6F84.count;
    Sprite* next = lbl_803D6F84.sprites;
    while (next) {
        p = next;
        while (p && (p->flags & 0x80)) p = p->next;
if (!p) next = 0; else { next = p->next;            int start = n;
            int tex = p->tex;
            int layer = p->layer;
            int blend = p->flags & 0x800;
            while (p) {
                if (!(p->flags & 0x80)) {
                    if (p->tex == tex && (int)(p->flags & 0x800) == blend) {
                        p->flags |= 0x80;
                        *(Quad*)&lbl_803D6F84.pos[n] = *p->pos;
                        if (p->tex) *(QuadUV*)&lbl_803D6F84.uv[n] = *p->uv;
                        if (p->flags & 0x20) {
                            *(U32*)&lbl_803D6F84.col[n] = p->colors[0];
                            *(U32*)&lbl_803D6F84.col[n + 1] = p->colors[0];
                            *(U32*)&lbl_803D6F84.col[n + 2] = p->colors[0];
                            *(U32*)&lbl_803D6F84.col[n + 3] = p->colors[0];
                        } else {
                            struct C4 { U32 a, b, c, d; };
                            *(C4*)&lbl_803D6F84.col[n] = *(C4*)(U32*)p->colors;
                        }
                        if (p->flags & 0x100) {
                            for (int k = 0; k < 4; k++) {
                                unsigned r = (unsigned)(p->tint[k].r * p->alpha) >> 8;
                                if (r > 0xff) r = 0xff;
                                unsigned g = (unsigned)(p->tint[k].g * p->alpha) >> 8;
                                if (r > 0xff) g = 0xff;   // the original tests r here, twice
                                unsigned b = (unsigned)(p->tint[k].b * p->alpha) >> 8;
                                if (r > 0xff) b = 0xff;
                                lbl_803D6F84.col[n + k].r = r;
                                lbl_803D6F84.col[n + k].g = g;
                                lbl_803D6F84.col[n + k].b = b;
                            }
                        } else if (p->flags & 0x400) {
                            for (int k = 0; k < 4; k++)
                                lbl_803D6F84.col[n + k].a = Scale(p->tint[k].a, p->alpha);
                        }
                        n += 4;
                    } else if (p->layer != layer) {
                        p = 0;
                    }
                }
                if (p) p = p->next;
            }
            if (!tex) fn_802B22BC(0, 0, 0, 0, 0, 0, 0);
            else fn_802B22BC(0, 1, tex, 3, 0, 0, 1);
            if (blend & 0x800) fn_802B1920(3, 8);
            else fn_802B1920(3, 1);
            fn_802B1C4C();
            int cnt = n - start;
            fn_80198560(&lbl_803D6F84.pos[start], cnt * sizeof(Pos));
            fn_80198560(&lbl_803D6F84.uv[start], cnt * sizeof(UV));
            fn_80198560(&lbl_803D6F84.col[start], cnt * sizeof(Color));
            fn_802B8FE0(5, start, cnt);
            fn_802B1C94();
        }
    }
    lbl_803D6F84.count = n;
    fn_802B1C0C(0x16);
    fn_802BA2C4(0);
    fn_802BA254();
    fn_802BA2C4(1);
    fn_802BA254();
}
