#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80382D50[];
float fn_8026BB38(void* o, void* a, void* b);
}
// Index of the point (table of 12-byte entries at +0x1c) nearest to the given point.
extern "C" int fn_8026DF2C(char* o, char* p)
{
    int best = 0;
    float bd = lbl_80382D50[0];
    int i = 0;
    int off = 0;
    if (i < PORT_F(S32, o, 0x18)) {
        do {
            float d = fn_8026BB38(o, PORT_F(char*, o, 0x1c) + off, p);
            if (d < bd) {
                bd = d;
                best = i;
            }
            i++;
            off += 0xc;
        } while (i < PORT_F(S32, o, 0x18));
    }
    return best;
}
