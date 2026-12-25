#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
int fn_8011551C(void*);
int fn_8023BD8C(void*, int);
void fn_8011E308(void*, int);
void* fn_80086358(void*, int);
}

struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline void SetDir(char* o, Vec3f d) { F(Vec3f, o, 0x5fa4) = d; }

// Script (object, x, y, z, t): unless busy, reset the controller; otherwise aim the object along
// its facing with target (x, y, z) and time t.
extern "C" void Avatar__LaunchWeaponAtTarget(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    float t = ts_PopFloat(a, b);
    if (!F(int, o, 0x6374) && !fn_8023BD8C(o, fn_8011551C(o))) {
        char* s = o + 0x5bfc;
        int one = 1;
        fn_8011E308(s, 0);
        fn_80086358(o + 0x5c4c, 0x6a);
        F(int, s, 0x3a4) = one;
    } else {
        char* s = o + 0x5bfc;
        Vec3f f;
        Vec3f p;
        Vec3f* pf = &f;
        *pf = ((Rot*)(o + 0x40))->Fwd();
        p.x = x;
        p.y = y;
        p.z = z;
        F(Vec3f, o, 0x5fc4) = p;
        F(float, s, 0x3b4) = t;
        F(int, s, 0x3c4) = 1;
        SetDir(o, *pf);
        F(int, s, 0x3c0) = 1;
    }
}
