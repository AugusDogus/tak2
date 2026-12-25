// Set-up of the swooshes and their generators.
#define OWNS_8029E9D4
#include "game/functions.h"
#include "game/effect.h"
#include "game/pool.h"

// Makes room for `streakCount` swooshes and `generatorCount` generators.
extern "C" int SwooshStreak__InitializeSystem(int streakCount, int generatorCount)
{
    memset(&lbl_803D7078, 0, sizeof(lbl_803D7078));
    if (streakCount) {
        lbl_803D7078.count = streakCount;
        lbl_803D7078.generatorCount = generatorCount;
        lbl_803D7078.streaks = (SwooshStreak*)MemAlloc(streakCount * sizeof(SwooshStreak), 8);
        SList__Init(&lbl_803D7078.free, 4);
        SList__LinkArray(&lbl_803D7078.free, lbl_803D7078.streaks, lbl_803D7078.count, sizeof(SwooshStreak));
        SList__Init(&lbl_803D7078.used, 4);
        SwooshStreak* s = lbl_803D7078.streaks;
        for (int i = 0; i < lbl_803D7078.count; i++, s++) {
            s->id = 0;
            s->flags = 0;
        }
        lbl_803D7078.generators = new PoolList<SwooshGenerator>(0, generatorCount);
        lbl_803D7078.generators->pool.unk_0C = 1;
        memset(lbl_803D7078.limitDefs, 0, sizeof(lbl_803D7078.limitDefs));
    }
    return 1;
}
