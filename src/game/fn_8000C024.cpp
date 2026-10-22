#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80345A98[];
#define VEC_ONE lbl_80345A98[0]
#include "math/vec.h"
extern "C" {
extern F32 lbl_80345A9C[];     // half width
void fn_802A4C90(int);           // begin strip
char* fn_8029AC10(int);          // camera
void fn_802A4E48(int, int, Vec3f*, Vec3f*);   // strip edge
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    return Vec3f(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
}

// Draw strip `h` as a camera-facing beam from *a to *b.
extern "C" void fn_8000C024(int h, Vec3f* a, Vec3f* b) {
    if (!h) return;
    fn_802A4C90(h);
    Vec3f d = *a - *b;
    Vec3f e = F(Vec3f, fn_8029AC10(0), 0x2c4) - *a;
    Vec3f n;
    n = Cross(d, e);
    n.Normalize();
    n *= lbl_80345A9C[0];
    Vec3f p, q;
    p = *a + n;
    q = *a - n;
    fn_802A4E48(h, 0, &p, &q);
    p = *b + n;
    q = *b - n;
    fn_802A4E48(h, 1, &p, &q);
}
