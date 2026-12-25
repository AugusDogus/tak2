#include "port/types.h"
#include "game/vtab.h"
// Writes the (count, value) pair for the entry: flagged entries give (0, value), others (value, 0).
extern "C" void Database__GetReferenceStorage(char* o, S32* p)
{
    int f = PORT_F(U16, o, 2) & 4;
    if (f) {
        int v = PORT_F(S32, o, 0x78);
        p[0] = 0;
        p[1] = v;
    } else {
        int v = PORT_F(S32, o, 0x78);
        p[1] = f;
        p[0] = v;
    }
}
