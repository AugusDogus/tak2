#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_8034746C[];
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
int fn_8023B958(void*, const char*, unsigned char*);
void fn_800B59C8(char*, Vec3f*);        // object grab point
void fn_80208F18(char*, char*, int, float);
}

// Script (object, node): attach the object to the caller's named node, keeping its offset from
// the grab point (+0x3c4).
extern "C" void fn_8002D59C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    char* self = F(char*, a, 0xc8);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    unsigned char idx;
    fn_8023B958(self, name, &idx);
    Vec3f t;
    fn_800B59C8(o, &t);
    F(Vec3f, o, 0x3c4) = F(Vec3f, o, 0x34) - t;
    fn_80208F18(o, self, idx, lbl_8034746C[0]);
    if (own && name) delete[] name;
}
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=0 PPC_RET=fn_802AB73C=0x92600000
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0x92600000 PPC_SEEDSTUB=1
