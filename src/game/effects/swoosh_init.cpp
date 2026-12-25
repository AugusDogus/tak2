// Set-up of the swooshes and their generators.
#include "game/functions.h"
#include "game/effect.h"
#include "game/pool.h"

enum { kSwooshNext = 0x4 };         // offset of SwooshStreak::next

SwooshMgr gSwooshMgr;

// Makes room for `streakCount` swooshes and `generatorCount` generators.
extern "C" int SwooshStreak__InitializeSystem(int streakCount, int generatorCount)
{
    memset(&gSwooshMgr, 0, sizeof(gSwooshMgr));
    if (streakCount) {
        gSwooshMgr.count = streakCount;
        gSwooshMgr.generatorCount = generatorCount;
        gSwooshMgr.streaks = (SwooshStreak*)MemAlloc(streakCount * sizeof(SwooshStreak), 8);
        SList__Init(&gSwooshMgr.free, kSwooshNext);
        SList__LinkArray(&gSwooshMgr.free, gSwooshMgr.streaks, gSwooshMgr.count, sizeof(SwooshStreak));
        SList__Init(&gSwooshMgr.used, kSwooshNext);
        SwooshStreak* swoosh = gSwooshMgr.streaks;
        for (int i = 0; i < gSwooshMgr.count; i++, swoosh++) {
            swoosh->id = 0;
            swoosh->flags = 0;
        }
        gSwooshMgr.generators = new PoolList<SwooshGenerator>(0, generatorCount);
        gSwooshMgr.generators->pool.unk_0C = 1;
        memset(gSwooshMgr.limitDefs, 0, sizeof(gSwooshMgr.limitDefs));
    }
    return 1;
}
