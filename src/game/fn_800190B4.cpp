#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
int fn_8011551C(void);
int fn_8023BD8C(void*, int);
void fn_8011E308(void*, int);
void* fn_80086358(void*, int);
}

struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline void SetDir(char* o, Vec3f d) { F(Vec3f, o, 0x5fa4) = d; }

// Script (object): unless the object is busy (+0x6374) or fn_8023BD8C fails, reset its
// controller and select slot 0x6a; otherwise aim it along its facing.
extern "C" void Avatar__LaunchWeapon(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if (!F(int, o, 0x6374) && !fn_8023BD8C(o, fn_8011551C())) {
        char* s = o + 0x5bfc;
        int one = 1;
        fn_8011E308(s, 0);
        fn_80086358(o + 0x5c4c, 0x6a);
        F(int, s, 0x3a4) = one;
    } else {
        char* s = o + 0x5bfc;
        Vec3f f;
        Vec3f* pf = &f;
        *pf = ((Rot*)(o + 0x40))->Fwd();
        F(int, s, 0x3c4) = 0;
        SetDir(o, *pf);
        F(int, s, 0x3c0) = 1;
    }
}
