#include "port/types.h"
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
    unsigned char alpha;                 // +0x1c
    char pad1d[0x3b];
    GP(Quad) pos;                           // +0x58
    char pad5c[0x20];
    GP(QuadUV) uv;                          // +0x7c
    unsigned char tint[4][4];            // +0x80
    GP(U32) colors;                    // +0x90
};
struct Batch {
    char pad[0x18];
    GP(Sprite) sprites;                     // +0x18
    char pad1c[0x18];
    GP(char) pos;                           // +0x34 12 bytes per vertex
    GP(char) uv;                            // +0x38 8 bytes per vertex
    GP(char) col;                           // +0x3c 4 bytes per vertex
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
void fn_802B8E6C(int, int, int, char*);
void fn_802B8F4C(int, int, int, char*);
void fn_802B8EDC(int, int, int, char*);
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
    unsigned short prev = 0;
    for (Sprite* s = lbl_803D6F84.sprites; s; s = s->next) {
        if (s->flags & 0x40) {
            s->flags |= 0x80;
        } else {
            unsigned short k = s->layer;
            s->flags &= ~0x80;
            visible++;
            if (k < prev) unsorted = 1;
            prev = k;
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
    Batch* b = &lbl_803D6F84;
    fn_802B8E6C(3, 1, 0, b->pos);
    fn_802B8F4C(2, 1, 0, b->uv);
    fn_802B8EDC(4, 0, 0, b->col);
    fn_802B8D7C(0);
    fn_802B8D7C(3);
    fn_802B8D7C(1);
    Sprite* next = b->sprites;
    int n = b->count;
    while (next) {
        Sprite* p = next;
        while (p && (p->flags & 0x80)) p = p->next;
        next = 0;
        if (!p) continue;
        next = p->next;
        unsigned blend = p->flags & 0x800;
        unsigned short tex = p->tex;
        unsigned short layer = p->layer;
        int start = n;
        for (; p; p = p->next) {
            if (p->flags & 0x80) continue;
            if (p->tex != tex || (p->flags & 0x800) != blend) {
                if (p->layer != layer) break;
                continue;
            }
            p->flags |= 0x80;
            *(Quad*)(b->pos + n * 0xc) = *p->pos;
            if (p->tex) *(QuadUV*)(b->uv + n * 8) = *p->uv;
            U32* c = (U32*)(b->col + n * 4);
            if (p->flags & 0x20) {
                ((U32*)(b->col + n * 4))[0] = p->colors[0];
                ((U32*)(b->col + n * 4))[1] = p->colors[0];
                ((U32*)(b->col + n * 4))[2] = p->colors[0];
                ((U32*)(b->col + n * 4))[3] = p->colors[0];
            } else {
                U32* src = p->colors;
                unsigned c0 = src[0], c3 = src[3], c1 = src[1], c2 = src[2];
                c[0] = c0;
                c[3] = c3;
                c[1] = c1;
                c[2] = c2;
            }
            if (p->flags & 0x100) {
                for (int k = 0; k < 4; k++) {
                    unsigned r = Scale(p->tint[k][0], p->alpha);
                    unsigned g = Scale(p->tint[k][1], p->alpha);
                    unsigned bl = Scale(p->tint[k][2], p->alpha);
                    b->col[(n + k) * 4 + 0] = r;
                    b->col[(n + k) * 4 + 1] = g;
                    b->col[(n + k) * 4 + 2] = bl;
                }
            } else if (p->flags & 0x400) {
                for (int k = 0; k < 4; k++)
                    b->col[(n + k) * 4 + 3] = Scale(p->tint[k][3], p->alpha);
            }
            n += 4;
        }
        if (tex) fn_802B22BC(0, 1, tex, 3, 0, 0, 1);
        else fn_802B22BC(0, 0, 0, 0, 0, 0, 0);
        if (blend) fn_802B1920(3, 8);
        else fn_802B1920(3, 1);
        fn_802B1C4C();
        int cnt = n - start;
        fn_80198560(b->pos + start * 0xc, cnt * 0xc);
        fn_80198560(b->uv + start * 8, cnt * 8);
        fn_80198560(b->col + start * 4, cnt * 4);
        fn_802B8FE0(5, start, cnt);
        fn_802B1C94();
    }
    lbl_803D6F84.count = n;
    fn_802B1C0C(0x16);
    fn_802BA2C4(0);
    fn_802BA254();
    fn_802BA2C4(1);
    fn_802BA254();
}
