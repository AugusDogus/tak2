#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);                 // new

extern GP(const char) lbl_80390D14[];   // 15 node names
extern S32 lbl_80405F88;
extern F32 lbl_80347040[], lbl_80347044[];
extern const F32 lbl_80406F74;     // pi / 4
extern F32 lbl_80406F6C;           // 2 pi
float fn_801CDFCC(S32*, float, float);
int fn_801CDEFC(S32*, int, int);
void* fn_8023B9F8(void*, const char*);
void fn_80285C44(void*, void*, void*, Vec3f*, float, float);
}

// Script (fire): attach a fire effect to a random one of 15 nodes with a random orientation.
extern "C" void fn_8002383C(char* a, void* b) {
    const char* name = lbl_80390D14[fn_801CDEFC(&lbl_80405F88, 0, 14)];
    char* f = (char*)fn_802AB650(a, b);
    void* sys = F(void*, f, 0x8);
    void* fx = F(void*, F(char*, F(char*, f, 0), 0x30), 0x78);
    void* node = fn_8023B9F8(sys, name);
    Vec3f r;
    Vec3f* pr = &r;
    r.x = fn_801CDFCC(&lbl_80405F88, lbl_80347040[0], lbl_80406F74);
    pr->y = fn_801CDFCC(&lbl_80405F88, lbl_80347040[0], lbl_80406F6C);
    pr->z = fn_801CDFCC(&lbl_80405F88, lbl_80347040[0], lbl_80406F74);
    fn_80285C44(fx, sys, node, pr, fn_801CDFCC(&lbl_80405F88, lbl_80347040[0], lbl_80347044[0]), lbl_80347040[0]);
}
