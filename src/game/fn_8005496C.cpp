#include "port/types.h"
// Clear the 19 latched-button words at +0x16c (last first).
extern "C" void fn_8005496C(char* r) {
    int z = 0;
    S32* p = (S32*)(r + 0x1b0);
    for (int i = 18; i >= 0; i--) *p-- = z;
}
