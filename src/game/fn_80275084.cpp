#include "port/types.h"
#include "game/vtab.h"
// The halfword at +2 (0 for null).
extern "C" unsigned fn_80275084(char* p)
{
    if (!p) return 0;
    return PORT_F(U16, p, 2);
}
