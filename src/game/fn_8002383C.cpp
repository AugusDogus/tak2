#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);                 // new

extern GP(const char) lbl_80390D14[];   // 15 node names
extern S32 lbl_80405F88;
extern F32 lbl_80347040[], lbl_80347044[];
extern const F32 lbl_80406F74;     // pi / 4
extern F32 lbl_80406F6C;           // 2 pi
float RandRange(S32*, float, float);
int Rand__RangeInt(S32*, int, int);
void* fn_8023B9F8(void*, const char*);
int fn_80285C44(void*, void*, void*, float, Vec3f*, float);
}

// Script (fire): attach a fire effect to a random one of 15 nodes with a random orientation.
extern "C" void Mummy__AttachWeapon(char* a, void* b) {
    const char* name = lbl_80390D14[Rand__RangeInt(&lbl_80405F88, 0, 14)];
    char* f = (char*)ts_PopInt(a, b);
    void* sys = F(void*, f, 0x8);
    void* fx = F(void*, F(char*, F(char*, f, 0), 0x30), 0x78);
    void* node = fn_8023B9F8(sys, name);
    Vec3f r;
    Vec3f* pr = &r;
    r.x = RandRange(&lbl_80405F88, lbl_80347040[0], lbl_80406F74);
    pr->y = RandRange(&lbl_80405F88, lbl_80347040[0], lbl_80406F6C);
    pr->z = RandRange(&lbl_80405F88, lbl_80347040[0], lbl_80406F74);
    fn_80285C44(fx, sys, node, RandRange(&lbl_80405F88, lbl_80347040[0], lbl_80347044[0]), pr, lbl_80347040[0]);
}
