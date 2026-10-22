#include "port/types.h"
// Advances the cursor (+0x58) in the member at +0x4c; returns the member while the index is below the count, else 0.
extern "C" char* fn_8023551C(char* o)
{
    char* m = o + 0x4c;
    char* r = 0;
    int i = PORT_F(S32, m, 0xc) + 1;
    PORT_F(S32, m, 0xc) = i;
    if (i < PORT_F(S32, PORT_F(char*, m, 8), 0x18)) r = m;
    return r;
}
