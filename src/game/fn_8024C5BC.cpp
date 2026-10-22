#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" void fn_801BDE90(void* v, Vec3f* n, void* p, int k);
// Applies the negated vector (+0xe8) when moving (+0x78 / +0x74), then recurses into the chain (+0x38).
extern "C" void fn_8024C5BC(char* o)
{
    if (PORT_F(S32, o, 0x78) || PORT_F(S32, o, 0x74)) {
        Vec3f* v = (Vec3f*)(o + 0xe8);
        Vec3f n;
        n.x = -v->x;
        n.y = -v->y;
        n.z = -v->z;
        fn_801BDE90(v, &n, o + 0xf8, 6);
    }
    char* c = PORT_F(char*, o, 0x38);
    if (c) fn_8024C5BC(c);
}
