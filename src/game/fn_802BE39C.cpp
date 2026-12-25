#include "port/types.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
};
// TEV state: a display list that is loaded when it changes.
struct TevState { char dl[0xb14]; S32 dlSize; };
struct Render { char pad[0x10]; GP(TevState) cur; char pad14[0xc]; S32 locked; };
struct Prim { S32 first; U16 count, verts; };
// Index strips of a mesh with the textures and states of its layers.
struct Strips {
    GP(Prim) prims;                      // +0x00
    S32 nPrims;                          // +0x04
    char pad08[0x28];
    GP(TevState) tev[8];                 // +0x30
    S16 tex[8];                          // +0x50
    U8 wrapS[8], wrapT[8], filter[8], blend[8];   // +0x60
    GP(char) list;                       // +0x80
    S32 listSize;                        // +0x84
};
struct Verts {
    U32 flags;                           // +0x00 1 colour, 2 normal
    S32 uv[8];                           // +0x04
    char pad24[8];
    S32 data;                            // +0x2c
    char pad30[4];
    U32 layers;                          // +0x34
    S32 colOfs, pad3c, nrmOfs;           // +0x38
    S32 uvOfs[8];                        // +0x44
    char pad64[0x20];
    S32 frameSize;                       // +0x84 (low byte: stride)
    S32 drawn;                           // +0x88
    U8 Stride() const { return ((const U8*)&frameSize)[3]; }
};
struct Mesh { GP(Verts) v; };
struct Inst { GP(Mesh) mesh; char pad04[8]; S32 mode; S32 layers; GP(Strips) s; };
extern "C" {
extern GP(Render) gGfxContext;
extern char lbl_804058E8;
void fn_802BE8DC(Strips*, Verts*, int);
void RenderState__Change(int, int);              // set render state
int fn_802B1C34(int);                    // render state value
void fn_802B23A0(int);
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void MatrixStack__Pop(void);
void MatrixStack__Load(const M4*);             // load a 4x4 matrix
void Gfx__SetMaterialChannel(Render*, int, char*);   // material colour
void GXSetArray(int, int, unsigned char);          // GXSetArray
void fn_802BFDA8(unsigned short, int, int, int);    // texture wrap
void fn_802BFEB4(unsigned short, int, int);         // texture filter
int fn_802C00C0(unsigned short, int, int);          // bind texture
void GXCallDisplayList(void*, int);            // GXCallDisplayList
}
static inline void Load(Render* r, TevState* t)
{
    if (!r->locked && r->cur != t) {
        GXCallDisplayList(t, t->dlSize);
        r->cur = t;
    }
}
// Draw a mesh instance: world = a * b, the vertex arrays of frame n, one display list per textured
// layer with its own texture matrix c[i].
extern "C" void fn_802BE39C(Inst* o, const M4* a, const M4* b, const M4* c, int n)
{
    Verts* v = o->mesh->v;
    if (o->s->nPrims == 0 || !o->mesh) return;
    if (!o->s->list) fn_802BE8DC(o->s, v, o->mode);
    PORT_TEMP0(M4, w);
    w = *a * *b;
    RenderState__Change(2, 2);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Push();
    fn_802BA2C4(1);
    MatrixStack__Push();
    MatrixStack__Load(&w);
    int k = 0;
    if (fn_802B1C34(0x17) == 1 && (v->flags & 2)) k = 2;
    if (v->flags & 1) k |= 1;
    Gfx__SetMaterialChannel(gGfxContext, k, &lbl_804058E8);
    GXSetArray(9, v->data + n * v->frameSize, v->Stride());
    GXSetArray(0xa, v->data + n * v->frameSize + v->nrmOfs, v->Stride());
    GXSetArray(0xb, v->data + n * v->frameSize + v->colOfs, v->Stride());
    U32 layers = o->layers == -1 ? v->layers : o->layers;
    for (U32 i = 0; i < layers; i++) {
        if (v->uv[i] && o->s->tex[i]) {
            GXSetArray(0xd, v->data + n * v->frameSize + v->uvOfs[i], v->Stride());
            fn_802B23A0(0);
            fn_802BA2C4(2);
            MatrixStack__Load(&c[i]);
            RenderState__Change(3, o->s->blend[i]);
            fn_802BFDA8(o->s->tex[i], o->s->wrapS[i], o->s->wrapT[i], 0);
            fn_802BFEB4(o->s->tex[i], o->s->filter[i], 0);
            fn_802C00C0(o->s->tex[i], 0, 0);
            Load(gGfxContext, o->s->tev[i]);
            GXCallDisplayList(o->s->list, o->s->listSize);
            v->drawn = 1;
        }
    }
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Pop();
    fn_802BA2C4(1);
    MatrixStack__Pop();
}
