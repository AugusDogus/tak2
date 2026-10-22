#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { S32 pad0; S32 level; char pad8[8]; U32 players; char pad14[4]; S32 split; S32 timer; };
struct Globals {
    char pad0[0x3c]; S32 ctrl; char pad40[0x3a0 - 0x40];
    GP(LevelInfo) info; char pad3a4[0x3d0 - 0x3a4];
    S32 view[2]; S32 split; GP(char) players[2];
};
struct Obj { char pad[8]; virtual void v0(); virtual void Stop(); };   // vptr +8, Stop +0x10
// Stop the object at +0x3878 (if any) and clear the level timer flag.
extern "C" void fn_80066BB8(Globals* g)
{
    Obj* o = F(Obj*, g, 0x3878);
    if (o) o->Stop();
    g->info->timer = 0;
}
