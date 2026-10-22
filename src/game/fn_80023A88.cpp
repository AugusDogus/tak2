#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);                 // new

extern const float lbl_80347058[], lbl_8034705C[];
void fn_8023AF58(void*, float);
}

// Script (object): fn_8023AF58(object, 0). (An unused offset vector is built first.)
extern "C" void fn_80023A88(char* a, void* b) {
    float z = lbl_80347058[0];
    Vec3f v(z, lbl_8034705C[0], z);
    fn_8023AF58(fn_801D5FBC(a, b, 0), z);
}
