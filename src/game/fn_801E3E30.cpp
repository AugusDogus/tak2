#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_80206C10(void* o, float);
void fn_801E2C4C(void* o, float dt);
}
// Updates the object; when no override is set, recomputes the world position (+0x27c) as local (+0x288) * rotation (+0x40) + origin (+0x34).
extern inline void Inline1(char* o, float dt) {
        fn_80206C10(o, dt);
        fn_801E2C4C(o, dt);
        if (!PORT_F(S32, o, 0x270))
            PORT_F(Vec3f, o, 0x27c) = PORT_F(Vec3f, o, 0x288) * PORT_F(Mtx33, o, 0x40) + PORT_F(Vec3f, o, 0x34); }
extern "C" void fn_801E3E30(char* o, float dt)
{
    if (PORT_F(S32, o, 0x250)) {
        Inline1(o, dt);
    }
}
