#include "port/types.h"
extern "C" {
char* fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
void fn_802AB564(void* o, int ch, int v);
}
// Pushes the three floats of the vector the channel points to (-1, -1, -1 when it is 0).
extern "C" void fn_801E07D4(char* o, int ch)
{
    char* p = fn_802AB650(o, ch);
    if (p) {
        fn_802AB5A4(o, ch, PORT_F(F32, p, 0));
        fn_802AB5A4(o, ch, PORT_F(F32, p, 4));
        fn_802AB5A4(o, ch, PORT_F(F32, p, 8));
    } else {
        fn_802AB564(o, ch, -1);
        fn_802AB564(o, ch, -1);
        fn_802AB564(o, ch, -1);
    }
}
