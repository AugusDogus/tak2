#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
extern F32 lbl_803D5278[];  // frame time
float fn_8018D424(float);     // sinf

}

// Script (object, speed, strafe): move the caller in its own frame: forward at speed, sideways
// at strafe * dt, and down toward the object when above it; speed ramps up by 0.45 per call
// until 5. Pushes the new speed.
extern "C" void fn_8002BFE8(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float t = fn_802AB6B8(a, b);
    int speed = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f* sp = &F(Vec3f, self, 0x34);
    Vec3f v(0.0f, 0.0f, t);
    Vec3f* pv = &v;
    if (F(float, o, 0x38) < sp->y) pv->y = (F(float, o, 0x38) - sp->y) * 1.5f;
    float dt = lbl_803D5278[0];
    v.x = (float)speed * dt + v.x;
    v = *pv * F(Mtx33, self, 0x40);
    *sp = *sp + *pv * dt;
    if (t < 5.0f) t += 0.45f;
    fn_802AB5A4(a, b, t);
}
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_801D5FBC=0x92600000,fn_802AB650=2 PPC_POKE=a1+0xc8=0x92500000,0x92500038=0x40000000,0x803D5278=0x3d4ccccd,0x92600038=0x3f800000 PPC_RETF=fn_802AB6B8=1.0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_801D5FBC=0x92600000,fn_802AB650=0 PPC_POKE=a1+0xc8=0x92500000,0x92500038=0x40000000,0x803D5278=0x3d4ccccd,0x92600038=0x40400000 PPC_RETF=fn_802AB6B8=6.0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_801D5FBC=0x92600000,fn_802AB650=-3 PPC_POKE=a1+0xc8=0x92500000,0x92500038=0x40000000,0x803D5278=0x3d4ccccd,0x92600038=0x40000000 PPC_RETF=fn_802AB6B8=4.9
