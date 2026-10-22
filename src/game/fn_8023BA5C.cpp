#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_802AF580(void* p, int a, Vec3f* out);
// Returns the vector produced for the owner's object.
extern "C" Vec3f fn_8023BA5C(char* o, int a)
{
    Vec3f v;
    fn_802AF580(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), a, &v);
    return v;
}
