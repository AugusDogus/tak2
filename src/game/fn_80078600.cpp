#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId kClass_Protagonist[];
extern Vec3f lbl_803D6148[];
extern S32 gWorldObj410;
int Contact__GetPlane(char*, Vec3f*, Vec3f*);
void fn_80078728(char*, int, Vec3f*, Vec3f*, char*);
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Hit reaction: contact point/normal from the collision (or own position and the default),
// normal flipped when we are the collider, then react with the attacker's strength.
extern "C" void fn_80078600(char* o, S32* x, char* c)
{
    Vec3f p;
    Vec3f n;
    if (Contact__GetPlane(c, &p, &n) == 0) {
        p = F(Vec3f, o, 0x34);
        n = lbl_803D6148[0];
    }
    if (o == F(char*, c, 0x18)) Flip(n);
    if ((*x & kClass_Protagonist[0].mask) == kClass_Protagonist[0].val) fn_80078728(o, x[0x98 / 4], &p, &n, c);
    else fn_80078728(o, gWorldObj410, &p, &n, c);
}
