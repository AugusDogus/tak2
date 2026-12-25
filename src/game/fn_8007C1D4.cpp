#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
struct Fx { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void Release(int); };
extern "C" {
extern TypeId kClass_Avatar[];
void fn_8011B154(int, int, float);
char* fn_80099AD4(void*, int, Vec3f*, int);
void fn_8009A874(char*, int);
void fn_801E2328(Fx*);
void fn_8007FA3C(char*);
}
// Projectile end: kind 0x43 hits a player for 100, kind 0x42 releases its effect or spawns effect 0xd at pos;
// then remove this object (owns its literal).
extern "C" void fn_8007C1D4(char* o, Vec3f* pos, void* b, S32* target)
{
    int k = **F(GP(S32)*, o, 0x34c);
    if (k == 0x43) {
        if (target && (*target & kClass_Avatar[0].mask) == kClass_Avatar[0].val)
            fn_8011B154(target[0x5bf8 / 4], 1, 100.0f);
    } else if (k == 0x42 && !F(int, o, 0x44c)) {
        Fx* att = F(Fx*, o, 0x3c4);
        if (!att) {
            Vec3f p = *pos;
            fn_8009A874(fn_80099AD4(::operator new(0x648), 0xd, &p, -2), 1);
        } else {
            fn_801E2328(att);
            fn_8009A874((char*)att, 1);
            att->Release(0);
        }
    }
    F(Fx*, o, 0x3c4) = 0;
    fn_8007FA3C(o);
}
