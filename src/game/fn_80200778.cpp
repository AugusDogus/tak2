#include "port/types.h"
struct V3 { S32 x, y, z; };
// Reports the current entry (index, 3-word record, state) when bit 0 is set; returns whether it was.
extern "C" int fn_80200778(char* o, S32* idx, V3* v, S32* st)
{
    if (PORT_F(S32, o, 0x5e8) & 1) {
        *idx = PORT_F(S32, o, 0x5f0);
        *v = ((V3*)PORT_F(char*, o, 0x5f4))[PORT_F(S32, o, 0x5f0)];
        *st = PORT_F(S32, o, 0x5ec);
        return 1;
    }
    return 0;
}
