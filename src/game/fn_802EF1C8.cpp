#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802EF13C=0 PPC_FEWVALS=2
#include "math/vec.h"
struct Path { char pad[0x14]; virtual void Q0(); virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); virtual float Nearest(Vec3f p); };
struct M33 : Mtx33 { Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); } Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Body { char pad[0x34]; Vec3f pos; M33 rot; Vec3f size; };
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct State { char pad[0x20]; Vec3f pos; char pad2c[0x88]; GP(char) info; F32 t; F32 bc; };
struct Blob { U8 b0, flags; U16 h2; char pad4[0x88]; F32 alpha; char pad90[0x70]; State st; };
struct Group {
    GP(Body) b; char pad[0x14]; F32 lenSq; F32 frac; Vec3f along; Vec3f side; F32 len; GP(Path) path; F32 t;
    F32 f44; F32 width; F32 f4c; F32 nearSq; S32 onPath; GP(Blob) blobs; S32 count; S32 moving; S32 visible;
    void Update()
    {
        lenSq = (b->size * b->size).Ref().Sum();
        along = b->rot.Fwd();
        side = b->rot.Right();
        len = Min(fn_8018CF54(lenSq * frac), 1.0f);
        if (path) t = Max(path->Nearest(b->pos), 0.0f);
    }
};
static inline int OnPath(Group* g, const Blob& b, const Vec3f& p, Vec3f& d)
{
    d = b.st.pos - p;
    return g->t - b.st.t < g->width * 0.4f;
}
static inline int InView(Group* g, const Blob& b, const Vec3f& p, const Vec3f& n, Vec3f& d)
{
    d = b.st.pos - p;
    float r = g->nearSq; if (Dot(d, n) > 0.0f) return 1; return LenSq(d) < r;
}
struct Mgr { char pad[0x248]; F32 fadeScale; F32 fadeStart; F32 fadeRate; };
extern "C" {
extern F32 lbl_803D5278[];
int fn_802EF028(Mgr*, Group*, Vec3f*, Vec3f*, int);
int fn_802EF13C(Mgr*, Group*, Vec3f*, Vec3f*);
void fn_802EED80(Mgr*, Blob*, int, int);
void fn_802EF6F8(Mgr*, Group*);
void fn_802F0678(Mgr*, Group*, float, Blob*);
void fn_802EF760(Mgr*, Group*, Blob*);
}
static inline void Fade(Blob& b, float a) { b.alpha = Clamp(a, 0.0f, 1.0f); }
extern "C" void fn_802EF1C8(Mgr* o, Group* g, Vec3f* pos, Vec3f* dir, int n)
{
    g->Update();
    int k = fn_802EF028(o, g, pos, dir, n);
    int vis = fn_802EF13C(o, g, &pos[k], &dir[k]);
    if (vis != g->visible) {
        if (!vis) fn_802EED80(o, g->blobs, g->count, 0);
        else if (g->moving) fn_802EF6F8(o, g);
        g->visible = vis;
    }
    if (vis) {
        float dt = lbl_803D5278[0];
        for (int i = 0; i < g->count; i++) {
            fn_802F0678(o, g, dt, &g->blobs[i]);
            Vec3f d;
            int in = g->onPath ? OnPath(g, g->blobs[i], pos[k], d) : InView(g, g->blobs[i], pos[k], dir[k], d);
            if (in) {
                Fade(g->blobs[i], 1.0f - (LenSq(d) - o->fadeStart) * o->fadeScale);
            } else if (g->blobs[i].alpha > 0.1f) {
                g->blobs[i].alpha = Clamp(g->blobs[i].alpha - dt * o->fadeRate, 0.0f, 1.0f);
            } else if (g->moving) {
                fn_802EF760(o, g, &g->blobs[i]);
            } else {
                g->blobs[i].h2 |= 1;
            }
        }
    }
}
