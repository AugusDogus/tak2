#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB73C(void*, void*, S32*);
int fn_8023B958(void* actor, const char* name, unsigned char* node);
Vec3f fn_8023BF5C(void* actor, int node);      // node world position
void fn_802AB5A4(void*, void*, float);
}

// Script (node name): world position of the caller's node.
extern "C" void fn_80012768(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    unsigned char node;
    fn_8023B958(self, name, &node);
    Vec3f p = fn_8023BF5C(self, node);
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.y);
    fn_802AB5A4(a, b, p.z);
    if (own && name) delete[] name;
}
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=0 PPC_RET=fn_802AB73C=0x92600000
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0x92600000
