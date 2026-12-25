#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8029B220(void* e, int a, int b);
// Applies the argument to every entry (0xb0 bytes from +0xc; count at +4).
extern "C" void SecondaryModelSet__SetVisibilitySetByIndex(char* o, int a)
{
    int i = 0;
    if (i < PORT_F(S32, o, 4)) {
        int off = 0;
        do {
            i++;
            fn_8029B220(PORT_F(char*, o, 0xc) + off, a, 0);
            off += 0xb0;
        } while (i < PORT_F(S32, o, 4));
    }
}
