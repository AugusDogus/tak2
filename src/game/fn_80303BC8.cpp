#include "port/types.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    M4& Ref() { return *this; }
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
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
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
};
struct Prim { char p[0x1c]; };
struct Buf { S32 id; };
struct Tex { M4 mtx; };
struct Ring {
    GP(GP(Tex)) a; S32 n;
    GP(Tex)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Tex)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Mat { char p0[0x10]; GP(Ring) texs; };
struct Layer {
    char p0[8];
    char p8[3]; U8 fb;
    char pc[3]; U8 ff;
    char p10[3]; U8 f13;
    S32 kind;           // +0x14
    F32 su, sv;         // +0x18 texture scale
    F32 du, dv;         // +0x20 scroll speed
    char p28[0x60 - 0x28];
};
struct Water {
    char p0[0x40];
    GP(Mat) mat;
    char p44[0x148 - 0x44];
    F32 time;           // +0x148
    char p14c[0x1d8 - 0x14c];
    GP(Layer) layers;   // +0x1d8
    S32 nLayers;
    char p1e0[0x10];
    Buf bufs[5];        // +0x1f0
    Prim prims[5];      // +0x204
    char p290[4];
    Prim texPrims[10];  // +0x294
    Buf texBufs[10];    // +0x3ac
    char p3d4[0x41c - 0x3d4];
    Prim last;          // +0x41c
    Buf lastBuf;        // +0x438
    S16 hasLast;        // +0x43c
};
extern "C" {
extern M4 lbl_803D5FB8;
extern F32 lbl_80405984;
void WaterPool__InitRippleTree(Water*);
void fn_80303674(Water*);
float fmodf(float, float);
char* TextureMgr__CaptureScreenTexture(int, int, float);
void fn_802BDD70(Prim*, int, char*, int, int, int, int, int);
void fn_802C0C7C(Buf*);
void fn_802C0E3C(Buf*);
void fn_803037E0(Water*, int);
void fn_80303144(Water*, float, int);
void fn_802BE39C(Prim*, char*, M4*, M4*, int);
}
// Update the 2D animated layers of the water model p: per layer scroll/scale matrices, texture binds and
// the per-frame set-up of the layer and cell slots.
extern "C" void fn_80303BC8(Water* p, int unused, char* arg3)
{
    char* tex = 0;
    WaterPool__InitRippleTree(p);
    fn_80303674(p);
    PORT_TEMP0(M4, mats[8]);
    for (int i = 0; i < p->nLayers; i++) {
        mats[i].SetScale(p->layers[i].su, p->layers[i].sv, 1.0f);
        float tx = fmodf(p->time * p->layers[i].du, 1.0f);
        float ty = fmodf(p->time * p->layers[i].dv, 1.0f);
        {
            PORT_TEMP0(M4, t);
            t.SetTranslate(tx, ty, 0.0f);
            mats[i].Mul(mats[i], t.Ref());
        }
        if (p->layers[i].kind == 3) {
            if (tex == 0) tex = TextureMgr__CaptureScreenTexture(0, 0, lbl_80405984);
            fn_802BDD70(&p->prims[i], 0, tex, p->layers[i].fb, 1, 1, p->layers[i].ff, p->layers[i].f13);
        }
    }
    int i;
    int n = p->mat->texs->n;
    for (i = 0; i < n; i++) fn_802C0C7C(&p->texBufs[i]);
    for (i = 0; i < p->nLayers; i++) fn_802C0C7C(&p->bufs[i]);
    if (p->hasLast) fn_802C0C7C(&p->lastBuf);
    fn_803037E0(p, n);
    fn_80303144(p, 0.5f, 0);
    for (i = 0; i < p->nLayers; i++) {
        fn_802C0E3C(&p->bufs[i]);
        fn_802BE39C(&p->prims[i], arg3, &lbl_803D5FB8, &mats[i], 0);
    }
    for (i = 0; i < n; i++) {
        fn_802C0E3C(&p->texBufs[i]);
        Tex* t = p->mat->texs->At(i);
        fn_802BE39C(&p->texPrims[i], arg3, &lbl_803D5FB8, &t->mtx, 0);
    }
    if (p->hasLast) {
        fn_802C0E3C(&p->lastBuf);
        PORT_TEMP0(M4, id);
        id.SetIdentity();
        fn_802BE39C(&p->last, arg3, &lbl_803D5FB8, &id, 0);
    }
}
