#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern float lbl_80346854[], lbl_80346858[];  // 1.0, 0.97
}

struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script (a, b): 1 if b lies within ~14 degrees of a's facing (cos > 0.97).
extern "C" void Avatar__IsActorInLineOfSight(char* a, void* b) {
    char* o1 = ts_PopActor(a, b, 0);
    char* o2 = ts_PopActor(a, b, 0);
    Vec3f fwd = ((Rot*)(o1 + 0x40))->Fwd();
    Vec3f d = F(Vec3f, o2, 0x34) - F(Vec3f, o1, 0x34);
    float len = d.Length();
    d *= lbl_80346854[0] / len;
    ts_PushInt(a, b, (d * fwd).Ref().Sum() > lbl_80346858[0]);
}
