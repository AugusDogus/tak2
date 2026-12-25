#include "port/types.h"
// Initialises the fields (a one at +0xc).
extern "C" char* FmvQueue__Construct(char* o)
{
    int z = 0;
    char* v = o + 4;
    PORT_F(S32, v, 4) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, v, 8) = 1;
    PORT_F(S32, v, 0xc) = z;
    PORT_F(S32, o, 0) = z;
 return o; }
