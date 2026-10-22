#include "port/types.h"
#include "math/vec.h"
// Returns the squared distance between the point and the position (+0x34).
extern "C" float fn_80207A54(char* o, Vec3f* p)
{
    Vec3f d = *p - PORT_F(Vec3f, o, 0x34);
    return (d * d).Ref().Sum();
}
