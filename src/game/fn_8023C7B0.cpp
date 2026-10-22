#include "port/types.h"
#include "math/vec.h"
// Returns the component-wise product of the vector pointed to at +0xd8 and the scale vector at +0xe8.
extern "C" Vec3f fn_8023C7B0(char* o)
{
    Vec3f t = *PORT_F(Vec3f*, o, 0xd8) * PORT_F(Vec3f, o, 0xe8);
    return t;
}
