#include "port/types.h"
extern "C" {
void fn_8023D5A0(void* o, void* p, int i);
void fn_80275DF0(void* p);
}
// Resets the three slots (pairs at +0x1a8 stride 8, words at +0x1c0), running the update for the occupied ones, then reselects slot 0.
extern "C" void fn_8023D6B0(char* o, char* p)
{
    int z = 0;
    char* w = p + 0x1c0;
    char* e = p + 0x1a8;
    int off = 0;
    for (int i = 0; i < 3; i++) {
        char* e1 = p + 0x1ac;
        if (PORT_F(S32, e, 0) || PORT_F(S32, e, 4)) {
            fn_8023D5A0(o, p, i);
            fn_80275DF0(p);
        }
        PORT_F(S32, e, 0) = z;
        PORT_F(S32, e1, off) = z;
        e += 8;
        PORT_F(S32, w, 0) = z;
        off += 8;
        w += 4;
    }
    fn_8023D5A0(o, p, 0);
}
