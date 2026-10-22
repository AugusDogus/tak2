#include "port/types.h"
#include "game/vtab.h"
// Returns the first word of record i (16 bytes each) of the table at +0xc, or 0 when out of range.
extern "C" int fn_80257410(char* o, int i)
{
    char* t = PORT_F(char*, o, 0xc);
    if (t && i >= 0 && i < PORT_F(S32, o, 0)) return PORT_F(S32, t, i * 16);
    return 0;
}
