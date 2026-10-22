#include "port/types.h"
// Reads the next word from the cursor (0x7fffffff when the cursor is null).
extern "C" int fn_801E1E04(char* o)
{
    S32* p = PORT_F(S32*, o, 0);
    if (p) {
        int v = *p;
        PORT_F(S32*, o, 0) = p + 1;
        return v;
    }
    return 0x7fffffff;
}
