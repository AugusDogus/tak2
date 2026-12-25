#include "port/types.h"
#include "math/vec.h"
struct M4 {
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
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
// v times the transposed rotation part
static inline Vec3f MulT(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[0][1] + v.z * M.m[0][2],
                 v.x * M.m[1][0] + v.y * M.m[1][1] + v.z * M.m[1][2],
                 v.x * M.m[2][0] + v.y * M.m[2][1] + v.z * M.m[2][2]);
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
struct UV { F32 u, v; void Set(float a, float b) { u = a; v = b; } };
static inline Vec3f& Self(Vec3f& v) { return v; }
struct Color {
    U8 a, r, g, b;
    Color() {}
};
extern "C" {
extern S32 lbl_803D6A94[];               // current render pass id
struct Clock { char p0[0x1c]; F32 dt, time; };
extern Clock gTime;
extern char lbl_803E3BFC[];              // noise generator state
float sinf(float);                // sin
float cosf(float);                // cos
float floorf(float);                // floor
float fmodf(float, float);         // fmod
float PerlinNoise__TileableNoise1(char*, float, float);  // noise
}
static inline void AddV(UV& t, float v) { t.v += v; }
struct Table {
    GP(F32) v;
    F32 n;
    float Near(float t) { t = fmodf(t, 1.0f); return v[(int)(t * n + 0.5f)]; }
    float Lerp(float t)
    {
        t = fmodf(t, 1.0f);
        float x = t * n;
        float f = floorf(x);
        float c = floorf(x + 1.0f);
        float a = v[(int)f];
        float b = v[(int)c];
        return a + (b - a) * (x - f);
    }
};
// Wave generator: 1 sine, 2 cosine, 3 noise, 4 table lookup, 5 interpolated table.
struct Wave {
    S32 kind;
    F32 freq, amp;
    Table tbl;
    bool On() const { return kind != 0; }
    float Eval(float t, float ph)
    {
        switch (kind) {
        case 1: return amp * sinf(t * freq + ph);
        case 2: return amp * cosf(t * freq + ph);
        case 3: return amp * PerlinNoise__TileableNoise1(lbl_803E3BFC, fmodf(t * freq + ph, freq), freq);
        case 4: return amp * tbl.Near(t + ph);
        case 5: return amp * tbl.Lerp(t + ph);
        }
        return 0.0f;
    }
    float Apply(float base, float t, float ph) { return base + Eval(t, ph); }
};
// Texture layer of the surface.
struct Layer { S32 kind, sub; F32 w, h; Wave wu, wv; F32 su, sv, ou, ov, lo, hi, scale; char pad54[0xc]; };
struct Cell {
    GP(Vec3f) z0[2];
    GP(Vec3f) nrm[2];
    GP(Color) col[2];
    GP(UV) tex[2][6];
    U32 flags;           // 0x48
    Vec3f pos;           // 0x4c
    UV uv[6];            // 0x58
    F32 phase[3];        // 0x88
    UV uvPhase[6];       // 0x94
    Vec3f view;          // 0xc4
    F32 height;          // 0xd0
    char padd4[0xc];
    void SetTex(int k, const UV& t) { for (int i = 0; i < 2; i++) if (tex[i][k]) *tex[i][k] = t; }
    void SetNrm(const Vec3f& t) { for (int i = 0; i < 2; i++) if (nrm[i]) *nrm[i] = t; }
    // normal packed into the vertex colours
    void SetNrmCol(const Vec3f& n)
    {
        Vec3f one;
        Self(one).Set(1.0f, 1.0f, 1.0f);
        Vec3f v = (n + Self(one)) * 0.5f * 255.0f;
        Color c;
        c.a = (int)v.x;
        c.r = (int)v.y;
        c.g = (int)v.z;
        c.b = 0xff;
        for (int i = 0; i < 2; i++) if (col[i]) *col[i] = c;
    }
};
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34[4]; S32 uvOff[8]; };
struct VertBuf {
    GP(VbDesc) d;
    Vec3f& Pos(int i) { return *(Vec3f*)(d->data + i * d->stride); }
    UV& Uv(int i, int k) { return *(UV*)(d->data + (i * d->stride + d->uvOff[k])); }
};
struct Model { char pad[0xc]; S32 pass; };
struct Inst { char pad[0x10]; M4 mtx; char pad50[0x44]; GP(Model) model; };
struct Water {
    char pad[0x8c]; GP(Inst) inst;
    GP(Cell) cells; S32 w, h; F32 dx, dy, idx, idy; VertBuf mesh; char padb0[0x20]; S32 fd0;
    F32 farDist, nearDist, fdc;
    Wave wx, wy, wz;     // 0xe0, 0xf4, 0x108
    GP(char) layerSrc; S32 n;
    Layer layers[6];     // 0x124
    S32 f364, f368, f36c, f370, f374; char pad378[0x1c];
    U32 flags;           // 0x394
    F32 level, goal, speed;
    F32 time, dt;        // 0x3a4
    S32 f3ac;
};
extern "C" {
void fn_802C0C7C(VertBuf*);              // lock vertex buffer
void fn_802C0E3C(VertBuf*);              // unlock vertex buffer
void fn_802E5BAC(Water*);
Cell* fn_80308024(Water*, int, int);     // grid cell
void fn_80308040(Water*, int, int, Vec3f*, Layer*, UV*);   // in a4=3 a6=2 out a6=2
void fn_80308198(Water*, Cell*, Vec3f*, Layer*, UV*);      // in a3=3 a5=2 out a5=2
void fn_8030833C(Water*, Cell*, Layer*, UV*);              // in a4=2 out a4=2
void fn_80308274(Water*, int, int, Cell*, Layer*, UV*);    // in a6=2 out a6=2
Vec3f fn_802E4ED0(Water*, int, int);
}
static inline float Total(const Vec3f& v) { return v.Ref().Sum(); }
static inline float LenSqV(const Vec3f& v) { return Total((v * v).Ref()); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Ref().Ref().Sum(); }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = sqrtf(LenSqV(Self(v))); Self(v) *= 1.0f / l; return v; }
// Per-frame update of an animated surface grid `e` (water / cloth style mesh; +0x94 x +0x98 cells from
// fn_80308024, vertex buffer at +0xac, owner node +0x8c). Moves the surface level (+0x398 toward +0x39c at speed
// +0x3a0), brings the camera into grid space (m = view matrix), advances the texture scroll of every layer, then
// per cell: optional view vector (+0x368), animated vertex position (three wave generators at +0xe0 / +0xf4 /
// +0x108, phases per cell) inside the far radius +0xd4, and per-layer texture coordinates (scroll, generator
// by layer kind, uv waves) inside the near radius +0xd8. With +0x364 the normals (and packed normal colours,
// +0x36c) are refreshed afterwards.
extern "C" void fn_802E2140(Water* e, float dt, M4* m)
{
    if (!e->cells) return;
    if (e->flags & 1) return;
    if (e->inst->model->pass != lbl_803D6A94[0]) return;
    e->dt = dt;
    e->time += dt;
    M4 L;
    L = e->inst->mtx;
    float y = L.m[3][1];
    if (e->level != e->goal) {
        if (!(e->goal >= e->level)) {
            float d = e->speed * dt;
            e->level -= d;
            y -= d;
            if (!(e->level >= e->goal)) e->level = e->goal;
        } else {
            float d = e->speed * dt;
            e->level += d;
            y += d;
            if (!(e->level <= e->goal)) e->level = e->goal;
        }
    }
    L.m[3][1] = y;
    e->inst->mtx = L;
    Vec3f c;
    c = m->Pos();
    Vec3f cam = MulT(c, *m);
    Flip(cam);
    Vec3f p;
    p = e->inst->mtx.Pos();
    (p - cam).Length();
    Vec3f q;
    q = e->inst->mtx.Pos();
    PORT_TEMP(Vec3f, lc)(MulT(cam - q, e->inst->mtx));   // camera in grid space
    int normals = 1;
    float tm = gTime.time;
    float ft = gTime.dt;
    if (e->f374) fn_802E5BAC(e);
    fn_802C0C7C(&e->mesh);
    float far2 = e->farDist * e->farDist;
    float near2 = e->nearDist * e->nearDist;
    int i, j, k;
    for (int k = 0; k < e->n; k++) {
        if (!(__builtin_fabsf(e->layers[k].su) < 1.0000000116860974e-07f)) {
            float v = e->layers[k].ou;
            float per = 1.0f / e->layers[k].su;
            v += ft;
            per = __builtin_fabsf(per);
            if (!(v <= per)) v -= per;
            e->layers[k].ou = v;
        }
        if (!(__builtin_fabsf(e->layers[k].sv) < 1.0000000116860974e-07f)) {
            float v = e->layers[k].ov;
            float per = 1.0f / e->layers[k].sv;
            v += ft;
            per = __builtin_fabsf(per);
            if (!(v <= per)) v -= per;
            e->layers[k].ov = v;
        }
    }
    for (j = 0; j < e->h; j++) {
        for (i = 0; i < e->w; i++) {
            Cell* cell = fn_80308024(e, i, j);
            float d2 = LenSq(cell->pos - lc);
            int inFar, inNear;
            if (e->f3ac) {
                inFar = d2 < far2;
                inNear = d2 < near2;
            } else {
                inFar = 1;
                inNear = 1;
            }
            if (inFar) {
                if (e->f368) cell->view = Unit(lc - e->mesh.Pos(i + j * e->w));
                if ((cell->flags & 1) == 0) {
                    Vec3f pos = cell->pos;
                    if (e->wx.On()) pos.x = e->wx.Apply(pos.x, tm, cell->phase[0]);
                    if (e->wy.On()) pos.y = e->wy.Apply(pos.y, tm, cell->phase[1]);
                    if (e->wz.On()) pos.z = e->wz.Apply(pos.z, tm, cell->phase[2]);
                    pos.z += cell->height;
                    e->mesh.Pos(i + j * e->w) = pos;
                }
            }
            if (inNear) {
                for (k = 0; k < e->n; k++) {
                    PORT_TEMP0(UV, uv);
                    uv = cell->uv[k];
                    if (e->layers[k].su != 0.0f) uv.u += e->layers[k].su * e->layers[k].ou;
                    if (e->layers[k].sv != 0.0f) AddV(uv, e->layers[k].sv * e->layers[k].ov);
                    if (e->layers[k].kind == 1) fn_80308040(e, i, j, &lc, &e->layers[k], &uv);
                    else if (e->layers[k].kind == 2) fn_80308198(e, cell, &lc, &e->layers[k], &uv);
                    else if (e->layers[k].kind == 6) fn_8030833C(e, cell, &e->layers[k], &uv);
                    else if (e->layers[k].sub == 2) fn_80308274(e, i, j, cell, &e->layers[k], &uv);
                    if (e->layers[k].wu.On() || e->layers[k].wv.On()) {
                        if (e->layers[k].wu.On()) uv.u += e->layers[k].wu.Eval(tm, (cell->uvPhase + k)->u);
                        if (e->layers[k].wv.On()) uv.v += e->layers[k].wv.Eval(tm, (cell->uvPhase + k)->v);
                    }
                    e->mesh.Uv(i + j * e->w, k).Set(uv.u, uv.v);
                    cell->SetTex(k, uv);
                }
            }
        }
    }
    if (normals && e->f364) {
        for (j = 0; j < e->h; j++) {
            for (i = 0; i < e->w; i++) {
                Cell* cell = fn_80308024(e, i, j);
                if (cell->flags & 1) continue;
                Vec3f nrm = fn_802E4ED0(e, i, j);
                cell->SetNrm(nrm);
                if (e->f36c) {
                    cell->SetNrmCol(nrm);
                }
            }
        }
    }
    fn_802C0E3C(&e->mesh);
    e->f3ac = 1;
}
