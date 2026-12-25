#include "port/types.h"
extern "C" {
void fn_8020973C(void* o);
int fn_80250C08(void* o);
void CSimple_UpdateCollisionMask(void* o);
}
// Updates; when active stores the query result at +0x3a4 and restarts when the state at +0x538 changed.
extern "C" void fn_801E4F90(char* o)
{
    fn_8020973C(o);
    if (PORT_F(S32, o, 0x250)) {
        int r = fn_80250C08(o);
        int s = PORT_F(S32, o, 0x538);
        int c = PORT_F(S32, o, 0x51c);
        PORT_F(S32, o, 0x3a4) = r;
        if (c != s) {
            PORT_F(S32, o, 0x51c) = s;
            CSimple_UpdateCollisionMask(o);
        }
    }
}
