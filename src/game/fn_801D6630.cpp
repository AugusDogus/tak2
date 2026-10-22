#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_8023C384(char* p, int v);
}
// Passes the channel value to fn_8023C384 when it is 1, 2 or 3 (0 otherwise).
extern "C" void fn_801D6630(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    if (v == 1) {
    } else if (v == 2) {
    } else if (v == 3) {
    } else
        v = 0;
    fn_8023C384(PORT_F(char*, o, 0xc8), v);
}
