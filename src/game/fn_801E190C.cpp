#include "port/types.h"
extern "C" {
char* fn_802AF10C(int c, void* o, int b);
void fn_802AE4D8(int a, void* b);
}
// Finds the entry for c; stores its result or clears the slot.
extern "C" void fn_801E190C(char* o, int b, int c)
{
    if (fn_802AF10C(c, o, b))
        fn_802AE4D8(PORT_F(S32, o, 0), o + 4);
    else
        PORT_F(S32, o, 0) = 0;
}
