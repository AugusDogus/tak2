#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern float lbl_80346EB0[], lbl_80346EB4[];
extern char lbl_80345F64[];   // "head"
void* fn_8023B9F8(void*, const char*);
void fn_802AD470(void*, float);
}

// Script (object): reset the object's head scale (+0x6534..) and apply it to the "head" node.
extern "C" void DinkyHead__ResetAvatarHeadSize(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float one = lbl_80346EB0[0];
    F(float, o, 0x6534) = one;
    F(float, o, 0x6538) = one;
    F(float, o, 0x653c) = lbl_80346EB4[0];
    void* n = fn_8023B9F8(o, lbl_80345F64);
    if (n) fn_802AD470(n, F(float, o, 0x6534));
}
