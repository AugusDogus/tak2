#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" char* lbl_80404F64;
// Count shown for tab n of the player's inventory (0..2), 0 for other tabs.
extern "C" int fn_8006339C(void* self, int n)
{
    char* pl = ((Globals*)lbl_80404F64)->Get(0);
    if (n == 0) return (int)F(float, F(char*, pl, 0x5bf8), 0xcc);
    if (n == 1) return (int)F(float, F(char*, pl, 0x5bf8), 0xd8);
    if (n == 2) return (int)F(float, F(char*, pl, 0x5bf8), 0xe4);
    return 0;
}
