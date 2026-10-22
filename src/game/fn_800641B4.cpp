#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8029F9D8(int);
struct Blk { char d[0x3c]; };
// Destructor of the parameter block: release its three handles; delete it if asked.
extern "C" void fn_800641B4(char* o, int flag)
{
    fn_8029F9D8(F(int, o, 0x30));
    fn_8029F9D8(F(int, o, 0x34));
    fn_8029F9D8(F(int, o, 0x38));
    F(int, o, 0x30) = 0;
    F(int, o, 0x34) = 0;
    F(int, o, 0x38) = 0;
    if (flag & 1) delete (Blk*)o;
}
