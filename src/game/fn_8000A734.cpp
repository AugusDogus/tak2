#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(void) lbl_80405948;
extern GP(void) lbl_804060DC;
float fn_8018D424(float);
float fn_8018D25C(float);
float fn_801B6C44(float, float, float, float);       // ballistic range
struct Segment;
int fn_802DD678(void*, Segment*, Vec3f*, int);       // ray vs world in a2=6f
int fn_802FC184(void*, Segment*, Vec3f*, int);       // ray vs objects (-1: none) in a2=6f
void fn_802AB5A4(void*, void*, float);
}
struct Segment { Vec3f a, b; };

// Script: predicted landing point of a jump along the caller's heading (30 deg launch at speed
// 10). Returns the point; (0, 0, 0) and flag 0x100 if there is no ground there.
extern "C" void fn_8000A734(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    char* move = self + 0x2a0;
    Vec3f dir(fn_8018D424(F(float, move, 0x4)), 0.0f, fn_8018D25C(F(float, move, 0x4)));
    dir *= fn_8018D25C(0.5235987306f) * 10.0f;
    dir.y = fn_8018D424(0.5235987306f) * 10.0f;
    float t = fn_801B6C44(0.0f, 0.0f, dir.y, F(float, self, 0x534));
    dir.y = 0.0f;
    p += dir * t;
    Segment s;
    Vec3f hit;
    s.a = p;
    s.b = p;
    s.a.y = p.y + 5.0f;
    s.b.y = p.y - 5.0f;
    if (!fn_802DD678(lbl_80405948, &s, &hit, 0) && fn_802FC184(lbl_804060DC, &s, &hit, 0) == -1) {
        p.z = 0.0f;
        p.x = 0.0f;
        p.y = 0.0f;
        F(unsigned, F(char*, self, 0x80), 0x104) |= 0x100;
    }
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.y);
    fn_802AB5A4(a, b, p.z);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925002a4=0x3f000000,0x92500534=0x41200000,0x92500080=0x92510000,0x92510104=0 PPC_RET=fn_802DD678=0,fn_802FC184=0xffffffff
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925002a4=0x3f000000,0x92500534=0x41200000,0x92500080=0x92510000,0x92510104=0 PPC_RET=fn_802DD678=0,fn_802FC184=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925002a4=0x3f000000,0x92500534=0x41200000,0x92500080=0x92510000,0x92510104=0 PPC_RET=fn_802DD678=1
