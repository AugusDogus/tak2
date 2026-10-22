#include "port/types.h"
// Stores p at +4; returns whether it was non-null.
extern "C" int fn_801FD558(char* o, char* p)
{
    if (p) {
        PORT_F(char*, o, 4) = p;
        return 1;
    }
    return 0;
}
