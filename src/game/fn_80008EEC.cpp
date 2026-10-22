#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80345948[];
#define VEC_ONE lbl_80345948[0]
#include "math/vec.h"
extern "C" {
extern char lbl_80345930[];
extern float lbl_80345944[], lbl_8034594C[];
char* fn_802AB650(void*, void*);
char* fn_802ABAD4(void*, int, const char*);
void fn_802AB5A4(void*, void*, float);
}
// Script: point at a fixed distance from object arg0, away from its attachment (or from the
// caller), in the horizontal plane; returns x and z.
extern "C" void fn_80008EEC(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* att = fn_802ABAD4(F(void*, o, 0x80), 3, lbl_80345930);
    char* self = F(char*, a, 0xc8);
    Vec3f dir;
    if (att) dir = F(Vec3f, o, 0x34) - F(Vec3f, att, 0x34);
    else dir = F(Vec3f, self, 0x34) - F(Vec3f, o, 0x34);
    dir.y = 0.0f;
    dir.Normalize();
    dir *= lbl_8034594C[0];
    dir += F(Vec3f, o, 0x34);
    fn_802AB5A4(a, b, dir.x);
    fn_802AB5A4(a, b, dir.z);
}
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0x40a00000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40400000,0x92700038=0,0x9270003c=0x40800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0x92700000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0x40a00000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40400000,0x92700038=0,0x9270003c=0x40800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0x92700000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0x40a00000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40400000,0x92700038=0,0x9270003c=0x40800000,0x92700034=0x3f800000 PPC_SEEDSTUB=1
