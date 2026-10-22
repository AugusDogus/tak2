#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Item { S32 level; S32 index; U16 cost[3]; S16 pade; S32 unlocked; S32 found; S32 type; S32 id; char pad[0x28 - 0x20]; };
extern "C" {
extern GP(char) lbl_80404F64;
extern Item lbl_8039A5CC[];
}
// Can recipe i be mixed: each of its three ingredient costs is covered by the player's counts
// (owns its literal: the float-to-unsigned constant).
extern "C" int fn_80063A14(void* self, int i)
{
    char* pl = ((Globals*)lbl_80404F64)->Get(0);
    int r = 0;
    if (lbl_8039A5CC[i].cost[0] <= (unsigned)F(float, F(char*, pl, 0x5bf8), 0xe4))
        if (lbl_8039A5CC[i].cost[1] <= (unsigned)F(float, F(char*, pl, 0x5bf8), 0xd8))
            if (lbl_8039A5CC[i].cost[2] <= (unsigned)F(float, F(char*, pl, 0x5bf8), 0xcc))
                r = 1;
    return r;
}
