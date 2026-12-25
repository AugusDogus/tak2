#include "port/types.h"
#include "math/vec.h"
extern "C" int Skeleton__GetBoneModelPosition(void* p, int a, Vec3f* out);
// Returns the vector produced for the owner's object.
extern "C" Vec3f fn_8023BAB8(char* o, int a)
{
    Vec3f v;
    Skeleton__GetBoneModelPosition(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), a, &v);
    return v;
}
