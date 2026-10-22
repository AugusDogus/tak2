#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}
struct PathPt { char pad[0x28]; Vec3f pos; };
struct Path { char pad[0x8]; S32 count; GP(PathPt) pts; PathPt& Pt(int i) { return pts[i]; } };
static inline Vec3f Div(const Vec3f& v, float s) { float inv = 1.0f / s; return Vec3f(v.x * inv, v.y * inv, v.z * inv); }

// Script: push the midpoint of the last two points of the caller's path.
extern "C" void fn_80022A90(char* a, void* b) {
    Path* p = *F(GP(Path)*, F(char*, a, 0xc8), 0xa0);
    int n = p->count;
    int i = n - 1;
    int j = n - 2;
    Vec3f l = p->Pt(i).pos;
    Vec3f m = p->Pt(j).pos;
    Vec3f r = Div(l + m, 2.0f);
    fn_802AB5A4(a, b, r.x);
    fn_802AB5A4(a, b, r.y);
    fn_802AB5A4(a, b, r.z);
}
