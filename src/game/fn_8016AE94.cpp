#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_803656E8[];
extern F32 lbl_803656EC[];
float CPath_GetLength(char*);                     // segment length
Vec3f fn_8016AD48(char*, float);             // segment midpoint direction at t
}

static inline float Dot(const Vec3f& a, const Vec3f& b) { Vec3f p = a * b; return p.Ref().Sum(); }

// Near either end of the segment (within 0.5 of 0 or of its length), report whether d points out of the segment
// at that end; 0 in the middle.
extern "C" int fn_8016AE94(char* c, float t, Vec3f* d) {
    float k = lbl_803656E8[0];
    int r = 0;
    if (t <= k || t >= CPath_GetLength(c) - k) {
        Vec3f m;
        m = fn_8016AD48(c, t);
        Vec3f* pm = &m;
        if (t < k) *pm = Vec3f(-pm->x, -pm->y, -pm->z);
        if (Dot(*d, *pm) > lbl_803656EC[0]) r = 1;
    }
    return r;
}
