#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

}
struct PathPt { char pad[0x28]; Vec3f pos; };
struct Path { char pad[0x8]; S32 count; GP(PathPt) pts; PathPt& Pt(int i) { return pts[i]; } };
static inline Vec3f Div(const Vec3f& v, float s) { float inv = 1.0f / s; return Vec3f(v.x * inv, v.y * inv, v.z * inv); }

// Script: push the midpoint of the last two points of the caller's path.
extern "C" void Beehive__GetBonePos(char* a, void* b) {
    Path* p = *F(GP(Path)*, F(char*, a, 0xc8), 0xa0);
    int n = p->count;
    int i = n - 1;
    int j = n - 2;
    Vec3f l = p->Pt(i).pos;
    Vec3f m = p->Pt(j).pos;
    Vec3f r = Div(l + m, 2.0f);
    ts_PushFloat(a, b, r.x);
    ts_PushFloat(a, b, r.y);
    ts_PushFloat(a, b, r.z);
}
