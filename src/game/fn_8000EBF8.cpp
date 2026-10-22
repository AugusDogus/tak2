#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_80345BF8[], lbl_80345C04[];     // node names
char* fn_802AB73C(void*, void*, S32*);
char* fn_801D5A28(const char*);                  // object by name
int fn_8023B958(void* actor, const char* name, unsigned char* node);
Vec3f fn_8023BF5C(void* actor, int node);      // node world position
void fn_802AB5A4(void*, void*, float);
}
struct Target { char pad[8]; S32 state; Vec3f pos; };
struct TargetList { char pad[8]; S32 count; char pad2[0x30]; GP(Target) items; };

static inline void Aim(TargetList* l, const Vec3f& p) {
    int i = 0;
    if (i < l->count) {
        l->items[i].state = 0;
        l->items[i].pos = p;
    }
}

static inline void Out(void* a, void* b, const Vec3f& v) {
    fn_802AB5A4(a, b, v.x);
    fn_802AB5A4(a, b, v.y);
    fn_802AB5A4(a, b, v.z);
}

// Script: point the objects named by arg1 and arg0 at two nodes of the caller; returns both node
// positions (or zeros for a missing object).
extern "C" void fn_8000EBF8(char* a, void* b) {
    int own1, own2;
    char* name1 = fn_802AB73C(a, b, &own1);
    char* name2 = fn_802AB73C(a, b, &own2);
    char* self = F(char*, a, 0xc8);
    unsigned char node;
    Vec3f p1(0.0f, 0.0f, 0.0f);
    char* o = fn_801D5A28(name2);
    if (o) {
        fn_8023B958(self, lbl_80345BF8, &node);
        p1 = fn_8023BF5C(self, node);
        Aim(&F(TargetList, o, 0x40c), p1);
    }
    Vec3f p2(0.0f, 0.0f, 0.0f);
    o = fn_801D5A28(name1);
    if (o) {
        fn_8023B958(self, lbl_80345C04, &node);
        p2 = fn_8023BF5C(self, node);
        Aim(&F(TargetList, o, 0x40c), p2);
    }
    if (own1 && name1) delete[] name1;
    if (own2 && name2) delete[] name2;
    Out(a, b, p1);
    Out(a, b, p2);
}
// ppcdiff-run: PPC_RETSEQ=fn_801D5A28=0x92600000/0 PPC_POKE=0x92600414=1,0x92600440=0x92610000 PPC_AFTER=fn_802AB73C#1:a3+0=1;fn_802AB73C#2:a3+0=0 PPC_RET=fn_802AB73C=0x92700000
// ppcdiff-run: PPC_RETSEQ=fn_801D5A28=0/0x92600000 PPC_POKE=0x92600414=0 PPC_AFTER=fn_802AB73C#1:a3+0=0;fn_802AB73C#2:a3+0=1 PPC_RET=fn_802AB73C=0x92700000
// ppcdiff-run: PPC_RETSEQ=fn_801D5A28=0x92600000/0x92600000,fn_802AB73C=0/0x92700000 PPC_POKE=0x92600414=2,0x92600440=0x92610000 PPC_AFTER=fn_802AB73C#1:a3+0=1;fn_802AB73C#2:a3+0=1
// ppcdiff-run: PPC_RET=fn_801D5A28=0 PPC_AFTER=fn_802AB73C#1:a3+0=1;fn_802AB73C#2:a3+0=1 PPC_RETSEQ=fn_802AB73C=0x92700000/0
