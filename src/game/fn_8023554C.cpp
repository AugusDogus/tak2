#include "port/types.h"
// Returns the entry at the cursor (+0xc) of the table of the object at +8.
static inline S32& Inline1(S32* a, const int& b) { return a[b]; }
extern "C" int fn_8023554C(char* o)
{
    char* p = PORT_F(char*, o, 8);
    int i = PORT_F(S32, o, 0xc);
    return Inline1(PORT_F(S32*, p, 0x20), i);
}
