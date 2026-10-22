#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_8023BD8C=0 PPC_POKE=0x92506374=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_8023BD8C=1 PPC_POKE=0x92506374=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506374=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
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
static inline void Aim(char* o) {
    char* s = o + 0x5bfc;
    Vec3f f;
    Vec3f* pf = &f;
    *pf = ((Rot*)(o + 0x40))->Fwd();
    F(int, s, 0x3c4) = 0;
    SetDir(o, *pf);
    F(int, s, 0x3c0) = 1;
}

// Script (object): unless the object is busy (+0x6374) or fn_8023BD8C fails, reset its
// controller and select slot 0x6a; otherwise aim it along its facing.
extern "C" void fn_800190B4(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if (!F(int, o, 0x6374) && !fn_8023BD8C(o, fn_8011551C())) {
        char* s = o + 0x5bfc;
        fn_8011E308(s, 0);
        fn_80086358(o + 0x5c4c, 0x6a);
        F(int, s, 0x3a4) = 1;
    } else {
        Aim(o);
    }
}
