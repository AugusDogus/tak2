// fn_802F915C: generate the two-channel procedural texture lbl_804060E4 ((W+1) x (H+1) texels, W = lbl_804060E8, H = lbl_804060EC)
// from the wave layers of L: ring L+0 drives channel 0, ring L+8 channel 1. A layer (ring element) has a window (centre +0x1c/+0x20,
// half size +0x24, falloff +0x28, invert +0x2c), a weight +0x18, a frequency +0x14, a phase source (+0x34: per-texel phase table
// lbl_804060F0, else 2 pi u or 2 pi v) and a wave +0x30 (type 1 sin, 2 cos, 3 noise PerlinNoise__TileableNoise1, 4 table, 5 interpolated table;
// amplitude +8). Both channels are clamped to [0, 1] and stored; then the texture is (re)registered with the GX helpers by mode
// lbl_80406100, keep = 0 meaning a fresh upload.
#include "port/types.h"
struct M4;
struct Mesh;
struct Vec2f { F32 x, y; Vec2f() {} Vec2f(float a, float b) { x = a; y = b; } };
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    void SetUV(int i, const Vec2f& t) { *(Vec2f*)(d->data + (i * d->stride + d->uvOff)) = t; }
};
extern "C" {
extern const F32 lbl_80406F6C;           // 2 pi
extern F32 lbl_804060F4;
extern GP(VertBuf) lbl_804060E4;
extern GP(Mesh) lbl_804060E0;
extern S32 lbl_804060E8, lbl_804060EC, lbl_80406100, lbl_80406104;
extern GP(F32) lbl_804060F0;
extern char lbl_803E3BFC[];              // noise generator state
extern M4 lbl_803E74AC;
float fmodf(float, float);         // fmod
float floorf(float);                // floor
float sinf(float);                // sin
float cosf(float);                // cos
float PerlinNoise__TileableNoise1(char*, float, float);  // noise
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
int fn_802B1F64(float);
void RenderState__Change(int, int);
int fn_802B85E0();
void fn_802BDD70(Mesh*, int, int, int, int, int, int, int);
void fn_802BE39C(Mesh*, M4*, M4*, M4*, int);
int fn_802B7ED8();
int fn_802B7DF8();
void fn_802B7A88(float, int, int);
int fn_802B7D20(int, int, float);
int TextureMgr__CaptureScreenTexture(int, int, float);
}
struct Curve {
    GP(F32) tbl;
    F32 n;
    float Nearest(float t)
    {
        t = fmodf(t, 1.0f);
        return tbl[(int)(t * n + 0.5f)];
    }
    float Lerp(float t)
    {
        float x = fmodf(t, 1.0f) * n;
        float fl = floorf(x);
        float ce = floorf(x + 1.0f);
        float a = tbl[(int)fl];
        float b = tbl[(int)ce];
        return (b - a) * (x - fl) + a;
    }
};
// Wave generator: kind 1 sine, 2 cosine, 3 noise, 4 table lookup, 5 interpolated table.
struct Wave {
    S32 kind;
    F32 freq, amp;
    Curve c;
    float Eval(float t, float ph)
    {
        switch (kind) {
        case 1: return amp * sinf(t * freq + ph);
        case 2: return amp * cosf(t * freq + ph);
        case 3: return amp * PerlinNoise__TileableNoise1(lbl_803E3BFC, fmodf(t * freq + ph, freq), freq);
        case 4: return amp * c.Nearest(t + ph);
        case 5: return amp * c.Lerp(t + ph);
        }
        return 0.0f;
    }
};
static inline float Abs(float f) { return __builtin_fabs(f); }
static inline void Clip(float& v, float lo, float hi) { if (v < lo) v = lo; else if (v > hi) v = hi; }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
struct Ripple {
    char pad[0x14];
    F32 time, height;
    F32 x, y;               // +0x1c, centre of the window
    F32 size, fade;
    S32 invert;
    GP(Wave) wave;          // +0x30
    S32 scatter;            // +0x34, phase from the table instead of the position
    float Weight(float u, float v)
    {
        float wx = 1.0f, wy = 1.0f;
        float dx = Abs(u - x);
        float dy = Abs(v - y);
        if (dx > size) {
            dx -= size;
            wx = 1.0f - dx * fade;
            if (wx < 0.0f) wx = 0.0f;
        }
        if (dy > size) {
            dy -= size;
            wy = 1.0f - dy * fade;
            if (wy < 0.0f) wy = 0.0f;
        }
        float w = wx * wy;
        Clip(w, 0.0f, 1.0f);
        if (invert) w = 1.0f - w;
        return w;
    }
    float Eval(float u, float v, float pos, float phase)
    {
        float w = Weight(u, v);
        if (scatter) return w * height * wave->Eval(time, phase);
        return w * height * wave->Eval(time, pos * lbl_80406F6C);
    }
};
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
template <class T> struct RingRef { GP(Ring<T>) r; S32 owns; int Count() const { return r->count; } T* At(int i) { return r->At(i); } };
struct Ripples { RingRef<Ripple> u, v; };
extern "C" void fn_802F915C(int keep, Ripples* p)
{
    float top = 0.0f;       // largest height
    if (p->u.r->count == 0 && p->v.r->count == 0) return;
    float x = 0.0f;
    fn_802C0C7C(lbl_804060E4);
    for (int i = 0; i < lbl_804060E8 + 1; i++) {
        float y = 0.0f;
        float u = (float)i / (float)lbl_804060E8;
        for (int j = 0; j < lbl_804060EC + 1; j++) {
            float v = (float)j / (float)lbl_804060EC;
            Vec2f uv(u, v);
            float ph = lbl_804060F0[j + i * lbl_804060EC];
            int k;
            for (k = p->u.r->count - 1; k >= 0; k--) {
                { float b = uv.x; uv.x = b + p->u.r->At(k)->Eval(x, y, u, ph); }
                top = Max(top, p->u.r->At(k)->height);
            }
            for (k = p->v.r->count - 1; k >= 0; k--) {
                { float b = uv.y; uv.y = b + p->v.r->At(k)->Eval(x, y, v, ph); }
                top = Max(top, p->v.r->At(k)->height);
            }
            uv.x = Clamp(uv.x, 0.0f, 1.0f);
            uv.y = Clamp(uv.y, 0.0f, 1.0f);
            lbl_804060E4->SetUV(j + i * (lbl_804060EC + 1), uv);
            y += 1.0f / (float)(lbl_804060EC + 1);
        }
        x += 1.0f / (float)(lbl_804060E8 + 1);
    }
    fn_802C0E3C(lbl_804060E4);
    RenderState__Change(0x1e, fn_802B1F64(1.0f));
    if (lbl_80406100 == 1 && !keep) {
        fn_802BDD70(lbl_804060E0, 0, (short)fn_802B85E0(), 3, 0, 0, 1, 10);
        fn_802BE39C(lbl_804060E0, &lbl_803E74AC, &lbl_803E74AC, &lbl_803E74AC, 0);
    }
    int tex;
    if (keep) {
        tex = (short)fn_802B7ED8();
        if (!fn_802B7DF8()) tex = 0;
    } else {
        fn_802B7A88(1.0f, 1, lbl_80406104);
        if (lbl_80406100 == 4) tex = fn_802B7D20(0, 1, 1.0f);
        else tex = TextureMgr__CaptureScreenTexture(lbl_80406100 == 3, 1, 1.0f);
    }
    if (!tex) return;
    if (lbl_80406100 == 2 && !keep) {
        fn_802BDD70(lbl_804060E0, 0, (short)fn_802B85E0(), 3, 0, 0, 1, 10);
        fn_802BE39C(lbl_804060E0, &lbl_803E74AC, &lbl_803E74AC, &lbl_803E74AC, 0);
    }
    if (keep) {
        RenderState__Change(0x1e, fn_802B1F64(lbl_804060F4 * top));
        fn_802BDD70(lbl_804060E0, 0, tex, 3, 0, 0, 1, 1);
    } else {
        int wrap = 3;
        if (lbl_80406100 == 3) wrap = 7;
        fn_802BDD70(lbl_804060E0, 0, tex, wrap, 0, 0, 1, 1);
    }
    fn_802BE39C(lbl_804060E0, &lbl_803E74AC, &lbl_803E74AC, &lbl_803E74AC, 0);
    RenderState__Change(3, 1);
}
