#include "port/types.h"
#include "game/vtab.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct Vec2 {
    F32 x, y;
    Vec2() {}
    void Set(float ax, float ay) { x = ax; y = ay; }
};
struct UV {
    F32 u, v;
    UV() {}
    void Set(float a, float b) { u = a; v = b; }
};
struct Rgba { U8 r, g, b, a; };
struct Mtx44 { F32 m[4][4]; };
struct Color {
    F32 a, r, g, b;
    Color() {}
};
struct Vtx { F32 x, y, r, g, b, a, u, v; };
struct TexSet;
struct Widget {
    GP(Widget) parent;                   // +0x00
    GP(Widget) children;                 // +0x04
    char pad08[0x48];
    Color col;                           // +0x50
    Color mul;                           // +0x60 multiplier for the subtree
    Vtx v[4];                            // +0x70
    Vec2 off[4];                         // +0xf0 corner positions in the unit square
    char pad110[4];
    S32 visible;                         // +0x114
    char pad118[8];
    Mtx44 m;                             // +0x120
    char pad160[8];
    GP(GP(char)) sprites;                // +0x168
    S32 nSprites;                        // +0x16c
    char pad170[8];
    GP(TexSet) cacheTex;                 // +0x178
    S32 pad17c;
    S32 cacheIdx;                        // +0x180
    char pad184[0x14];
    VS8(a) VS1(b)
    virtual void Hide();                          // 9
    VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS1(j)
    virtual void GetCorners(Mtx44*, Vec3*);       // 67
    VS4(k)
    virtual int Frame();                          // 72
    VS8(l) VS6(n)
    virtual void BeginUpdate();                   // 87
    VS1(o)
    virtual void EndUpdate();                     // 89
};
extern "C" {
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
int fn_8029F828(char*, int);             // set sprite frame
U16 fn_802B7F44(TexSet*, int);           // texture id of entry
int fn_802BF53C(int, int);               // texture flag set
int fn_8029F578(char*, int, int, int, Vec3*, UV*, Rgba*);   // set sprite quad
int fn_8029F8F0(char*);
}
static inline int Bits(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return u.i;
}
// 0..1 (scaled by 255 / 2^23) plus 1.0: the low byte of the bits is the 0..255 value.
#define ZERO(f) (*(S32*)&(f) == 0)
// Widget::UpdateSprites: inherited colour, corner colours and uvs (bilinear over the deformed
// unit square when the shape is not the default one), screen positions.
extern "C" void fn_802D5154(Widget* w)
{
    if ((!w->children && (!w->visible || ZERO(w->col.a))) || !w->visible) {
        w->Hide();
        return;
    }
    Color col;
    col.a = w->col.a;
    col.r = w->col.r;
    col.g = w->col.g;
    col.b = w->col.b;
    for (Widget* p = w; p; p = p->parent) {
        col.a *= p->mul.a;
        col.r *= p->mul.r;
        col.g *= p->mul.g;
        col.b *= p->mul.b;
    }
    if (!w->visible || ZERO(col.a)) {
        w->Hide();
        return;
    }
    float sx = 1.0f / fn_802D2388();
    float sy = 1.0f / fn_802D23D4();
    w->BeginUpdate();
    if (!w->sprites || !w->sprites[0]) return;
    U16 frame = w->Frame();
    for (int i = 0; i < w->nSprites; i++) fn_8029F828(w->sprites[i], frame);
    Vec3 c[4];
    w->GetCorners(&w->m, c);
    Vec3 pos[4];
    UV uv[4];
    Rgba rgba[4];
    int deformed = 0;
    if (w->off[0].x > 0.0f || w->off[3].x > 0.0f || w->off[0].y > 0.0f || w->off[1].y > 0.0f || w->off[1].x < 1.0f
        || w->off[2].x < 1.0f || w->off[2].y < 1.0f || !(w->off[3].y >= 1.0f))
        deformed = 1;
    col.r *= 255.0f / 8388608.0f;
    col.g *= 255.0f / 8388608.0f;
    col.b *= 255.0f / 8388608.0f;
    col.a *= 255.0f / 8388608.0f;
    if (deformed) {
        for (int i = 0; i < 4; i++) {
            float fx = w->off[i].x;
            float fy = w->off[i].y;
            float w0 = (1.0f - fx) * (1.0f - fy);
            float w1 = fx * (1.0f - fy);
            float w2 = fx * fy;
            float w3 = (1.0f - fx) * fy;
            pos[i].Set(c[i].X() * sx, c[i].Y() * sy, c[i].Z());
            uv[i].Set(w->v[0].u * w0 + w->v[1].u * w1 + w->v[2].u * w2 + w->v[3].u * w3,
                      w->v[0].v * w0 + w->v[1].v * w1 + w->v[2].v * w2 + w->v[3].v * w3);
            float r = col.r * (w->v[0].r * w0 + w->v[1].r * w1 + w->v[2].r * w2 + w->v[3].r * w3) + 1.0f;
            float g = col.g * (w->v[0].g * w0 + w->v[1].g * w1 + w->v[2].g * w2 + w->v[3].g * w3) + 1.0f;
            float b = col.b * (w->v[0].b * w0 + w->v[1].b * w1 + w->v[2].b * w2 + w->v[3].b * w3) + 1.0f;
            float a = col.a * (w->v[0].a * w0 + w->v[1].a * w1 + w->v[2].a * w2 + w->v[3].a * w3) + 1.0f;
            rgba[i].r = Bits(r);
            rgba[i].g = Bits(g);
            rgba[i].b = Bits(b);
            rgba[i].a = Bits(a);
        }
    } else {
        for (int i = 0; i < 4; i++) {
            float r = col.r * w->v[i].r + 1.0f;
            float g = col.g * w->v[i].g + 1.0f;
            float b = col.b * w->v[i].b + 1.0f;
            float a = col.a * w->v[i].a + 1.0f;
            pos[i].Set(c[i].X() * sx, c[i].Y() * sy, c[i].Z());
            uv[i].Set(w->v[i].u, w->v[i].v);
            rgba[i].r = Bits(r);
            rgba[i].g = Bits(g);
            rgba[i].b = Bits(b);
            rgba[i].a = Bits(a);
        }
    }
    for (int i = 0; i < w->nSprites; i++) {
        if (!w->sprites[i]) continue;
        if (w->cacheIdx == 0x12345678)
            fn_8029F578(w->sprites[i], 0, frame, 0, pos, 0, rgba);
        else if (!fn_802BF53C(fn_802B7F44(w->cacheTex, w->cacheIdx), 8))
            fn_8029F578(w->sprites[i], 0, frame, 0, pos, uv, rgba);
        else {
            UV r[4];                     // rotated image: u and v exchanged
            r[0].u = uv[0].v;
            r[0].v = uv[0].u;
            r[1].u = uv[1].v;
            r[1].v = uv[1].u;
            r[2].u = uv[2].v;
            r[2].v = uv[2].u;
            r[3].u = uv[3].v;
            r[3].v = uv[3].u;
            fn_8029F578(w->sprites[i], 0, frame, 0, pos, r, rgba);
        }
        fn_8029F8F0(w->sprites[i]);
    }
    w->EndUpdate();
}
