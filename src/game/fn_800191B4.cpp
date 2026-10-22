#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline void SetDir(char* o, Vec3f d) { F(Vec3f, o, 0x5fa4) = d; }
static inline void Aim(char* o) {
    char* s = o + 0x5bfc;
    Vec3f f;
    Vec3f* pf = &f;
    *pf = ((Rot*)(o + 0x40))->Fwd();
    F(int, s, 0x3c4) = 0;
    SetDir(o, *pf);
    F(int, s, 0x3c0) = 1;
}

// Script (object): aim the object along its facing.
extern "C" void fn_800191B4(char* a, void* b) { Aim(fn_801D5FBC(a, b, 0)); }
