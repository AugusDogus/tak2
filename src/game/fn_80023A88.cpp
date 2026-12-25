#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);                 // new

extern const float lbl_80347058[], lbl_8034705C[];
void CActor_MarkForDeath(void*, float);
}

// Script (object): CActor_MarkForDeath(object, 0). (An unused offset vector is built first.)
extern "C" void Mummy__HeadReAttach(char* a, void* b) {
    float z = lbl_80347058[0];
    Vec3f v(z, lbl_8034705C[0], z);
    CActor_MarkForDeath(ts_PopActor(a, b, 0), z);
}
