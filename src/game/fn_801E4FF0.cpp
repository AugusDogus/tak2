#include "port/types.h"
extern "C" void fn_801E3D9C(void* o);
// When active, snapshots the state and clears +0x518.
extern "C" void fn_801E4FF0(char* o)
{
    if (PORT_F(S32, o, 0x250)) {
        fn_801E3D9C(o);
        PORT_F(S32, o, 0x518) = 0;
    }
}
