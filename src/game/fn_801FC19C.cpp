#include "port/types.h"
#include "math/vec.h"
extern "C" int fn_801FC230(void* o, Vec3f* v);
// Rotates the vector at +0x70 by the matrix of the owner (+0x40 of the object at +0) and passes the result on.
extern "C" int fn_801FC19C(char* o)
{
    Vec3f r = PORT_F(Vec3f, o, 0x70) * PORT_F(Mtx33, PORT_F(char*, o, 0), 0x40);
    return fn_801FC230(o, &r);
}
