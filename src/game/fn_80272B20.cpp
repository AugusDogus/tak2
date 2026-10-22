#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_801BAC74(void* p);
// Releases the three blocks of the record at +0xc and clears the slot; returns whether all succeeded (1 when there was no record).
extern "C" int fn_80272B20(char* o)
{
    char* c = PORT_F(char*, o, 0xc);
    if (c) {
        int a = fn_801BAC74(PORT_F(char*, c, 0x14));
        int b = fn_801BAC74(PORT_F(char*, c, 0x10));
        int r = (a != 0) & (b != 0);
        int d = fn_801BAC74(c);
        int res = (r != 0) & (d != 0);
        PORT_F(S32, o, 0xc) = 0;
        return res;
    }
    return 1;
}
