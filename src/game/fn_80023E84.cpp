#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80347148[], lbl_8034714C[];
#define VEC_ONE lbl_80347148[0]
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
float fn_802AB6B8(void*, void*);
void fn_8010F39C(char*, Vec3f*, float);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
static inline float DistSq(const Vec3f& a, const Vec3f& b) {
    Vec3f d = a - b;
    return (d * d).Ref().Sum();
}

// Script (range, speed): when the player is within sqrt(range) of the caller, push the player
// away horizontally by speed.
extern "C" void fn_80023E84(char* a, void* b) {
    float range = fn_802AB6B8(a, b);
    float speed = fn_802AB6B8(a, b);
    char* p = Player0();
    char* self = F(char*, a, 0xc8);
    Vec3f pos = F(Vec3f, p, 0x34);
    Vec3f* pp = &pos;
    if (DistSq(F(Vec3f, p, 0x34), F(Vec3f, self, 0x34)) < range) {
        Vec3f d = F(Vec3f, p, 0x34) - F(Vec3f, self, 0x34);
        d.Normalize();
        d = d * speed;
        pos.x += d.x;
        pp->z += d.z;
        fn_8010F39C(p, pp, lbl_8034714C[0]);
    }
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92500034=0x3f800000,0x92500038=0,0x9250003c=0,a1+0xc8=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=10.0/2.0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92500034=0x3f800000,0x92500038=0,0x9250003c=0,a1+0xc8=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0.5/2.0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92500034=0x3f800000,0x92500038=0,0x9250003c=0,a1+0xc8=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0,0x924003e4=0 PPC_RETFSEQ=fn_802AB6B8=10.0/2.0
