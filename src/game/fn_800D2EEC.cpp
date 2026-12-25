#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
struct Desc2 { S32 w[2]; };
char* MemAlloc(int, int);                    // aligned heap allocation
void* Heap_New(int);                         // new
Desc2* LoadModelDBL(char*, char*, int, int);     // level registry: object description by name
char* fn_800A08A0(char*, Desc2*, Vec3f*, char*, Vec3f*, Vec3f*, float, int, int, float);   // in a2=2 a3=3 a5=3 a6=3   construct an object
void fn_80253E94(char*, char*);                 // add to the object list
void Physics__SetGravity(Vec3f v);                      // in a1=3   set the gravity
extern char gDataPath[];                     // level registry
extern char* const gActorMgr;                      // object list
}
struct Helper {
    char pad0[0x19c]; F32 mass, invMass;
    void SetMass(float m) { mass = m; invMass = 1.0f / m; }
};
// Spawns a named helper object for the creature: a 12-byte list node (object, next) is pushed on the creature's
// list (+0xa78), the object is built from its description at pos/rot with the creature's rotation (+0x40), added
// to the world with flag 0x40000000, gravity set to -25 and its mass 25000 (inverse at +0x1a0).
extern "C" void fn_800D2EEC(char* o, char* name, Vec3f* pos, Vec3f* rot)
{
    Vec3f zero(0.0f, 0.0f, 0.0f);
    char* node = MemAlloc(0xc, 8);
    if (node == 0) return;
    Desc2* desc = LoadModelDBL(gDataPath, name, 0, 0);
    char* mem = (char*)Heap_New(0x37c);
    char* obj = fn_800A08A0(mem, desc, pos, o + 0x40, rot, &zero, 3.39e38f, 1, 1, 0.0f);
    F(GP(char), node, 0) = obj;
    fn_80253E94(gActorMgr, obj);
    F(GP(char), node, 4) = F(GP(char), o, 0xa78);
    F(GP(char), o, 0xa78) = node;
    F(U32, F(GP(char), node, 0), 0x108) = 0x40000000;
    Vec3f& g = zero;
    g.y = -25.0f;
    Physics__SetGravity(zero);
    F(GP(Helper), F(GP(char), o, 0xa78), 0)->SetMass(25000.0f);
}
