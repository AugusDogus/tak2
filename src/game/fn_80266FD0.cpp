#include "port/types.h"
#include "game/vtab.h"
// Allocates the two arrays of n words (+0 and +8) once.
extern "C" void SfxEnvPlayer__AllocSourceLists(int unused, char* p, int n)
{
    if (!PORT_F(S32, p, 0x18) && n) {
        int sz = n * 4;
        PORT_F(void*, p, 0) = new int[n];
        void* b = new int[n];
        PORT_F(void*, p, 8) = b;
        PORT_F(S32, p, 0x18) = n;
    }
}
