#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
void fn_802A4C90(int);           // begin strip
char* SceneMgr__FindSceneByType(int);          // camera
void fn_802A4E48(int, int, Vec3f*, Vec3f*);   // strip edge
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) {
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    SetCross(r, a, b);
    return r;
}

// Draw strip `h` as a camera-facing beam from *a to *b.
extern "C" void fn_8000C024(int h, Vec3f* a, Vec3f* b) {
    if (!h) return;
    fn_802A4C90(h);
    Vec3f d = *a - *b;
    Vec3f e = F(Vec3f, SceneMgr__FindSceneByType(0), 0x2c4) - *a;
    Vec3f n = Cross(d, e);
    n.Normalize();
    n *= 0.02f;
    Vec3f p, q;
    p = *a + n;
    q = *a - n;
    fn_802A4E48(h, 0, &p, &q);
    p = *b + n;
    q = *b - n;
    fn_802A4E48(h, 1, &p, &q);
}
