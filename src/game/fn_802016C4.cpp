#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" {
void fn_8024AE10(void* m, float, int v);
void fn_8020041C(void* o);
}
// Clears +0x58c; unless in state 3, writes the pending vector (+0x5f8) into the current entry when in state 1, then updates the member and the object.
extern "C" void fn_802016C4(char* o, float pf1)
{
    int z = 0;
    PORT_F(S32, o, 0x58c) = z;
    if (PORT_F(S32, o, 0x630) != 3) {
        char* m = o + 0x40c;
        if (PORT_F(S32, o, 0x5ec) == 1) {
            int i = PORT_F(S32, o, 0x5f0);
            V3* v = PORT_F(V3*, o, 0x5f8);
            if (i >= 0 && i < PORT_F(S32, m, 8)) {
                PORT_F(S32, PORT_F(char*, m, 0x3c) + i * 0x6c, 8) = z;
                PORT_F(V3, PORT_F(char*, m, 0x3c) + i * 0x6c, 0xc) = *v;
            }
        }
        fn_8024AE10(m, pf1, 0);
        fn_8020041C(o);
    }
}
