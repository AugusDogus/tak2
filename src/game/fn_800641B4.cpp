#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int EffectHandle__Release(int);
struct Blk { char d[0x3c]; };
// Destructor of the parameter block: release its three handles; delete it if asked.
extern "C" void fn_800641B4(char* o, int flag)
{
    EffectHandle__Release(F(int, o, 0x30));
    EffectHandle__Release(F(int, o, 0x34));
    EffectHandle__Release(F(int, o, 0x38));
    F(int, o, 0x30) = 0;
    F(int, o, 0x34) = 0;
    F(int, o, 0x38) = 0;
    if (flag & 1) delete (Blk*)o;
}
