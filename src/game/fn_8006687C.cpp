#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct LevelInfo { S32 pad0; S32 level; char pad8[8]; S32 players; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4]; GP(char) players[2]; };
// Nearest player to pos; its distance goes to *dist (owns its literal: the "far" start value).
extern "C" char* fn_8006687C(Globals* g, Vec3f* pos, F32* dist)
{
    float bd = 1e12f;
    char* best = 0;
    for (int i = 0; i < g->info->players; i++) {
        Vec3f d;
        d = F(Vec3f, g->players[i], 0x34) - *pos;
        float l = d.Length();
        if (!(l >= bd)) {
            best = g->players[i];
            bd = l;
        }
    }
    *dist = bd;
    return best;
}
