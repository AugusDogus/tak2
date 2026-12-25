#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopString(void*, void*, S32*);
int CActor_GetBoneMatrix(void* actor, const char* name, unsigned char* node);
Vec3f fn_8023BF5C(void* actor, int node);      // node world position
void ts_PushFloat(void*, void*, float);
}

// Script (node name): world position of the caller's node.
extern "C" void Simple__GetBonePosition(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int own;
    char* name = ts_PopString(a, b, &own);
    unsigned char node;
    CActor_GetBoneMatrix(self, name, &node);
    Vec3f p = fn_8023BF5C(self, node);
    ts_PushFloat(a, b, p.x);
    ts_PushFloat(a, b, p.y);
    ts_PushFloat(a, b, p.z);
    if (own && name) delete[] name;
}
