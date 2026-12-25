// DinkMeters, the meters in the fights of the Dinky games: places of the meters, and what is deleted with them.
#define OWNS_800ECCD0
#include "game/functions.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

// Two meters in a game for two players, one above the other or side by side; else three, the second and the third on the
// right side of the screen.
DinkMeters::DinkMeters()
{
    int count = 3;
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) count = 2;
    textures = 0;
    if (gLevels[gWorld->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) {
        meters[0].x = 30.0f;
        meters[0].y = 380.0f;
    } else {
        meters[0].x = 10.0f;
        meters[0].y = 20.0f;
    }
    meters[0].width = 128.0f;
    meters[0].height = 32.0f;
    meters[0].u0 = 0.0859375f;
    meters[0].u1 = 0.9140625f;
    meters[0].flip = 0;
    meters[0].shown = 0.0f;
    meters[0].value = 0.0f;
    meters[0].fill = 0;
    meters[0].frame = 0;
    meters[0].icon = 0;
    meters[0].label.Reset();
    if (count == 2) {
        if (gLevels[gWorld->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) {
            meters[1] = meters[0];
            meters[1].x = 290.0f;
        } else if (gWorld->setup->level == LEVEL_D_DART) {
            meters[1] = meters[0];
            meters[1].x = 320.0f;
        } else {
            meters[1] = meters[0];
            meters[1].y = 260.0f;
        }
    } else {
        meters[1] = meters[0];
        meters[1].x = 512.0f - meters[1].x;
        meters[1].flip = 1;
        meters[2] = meters[1];
        meters[2].y += meters[2].height + 8.0f;
    }
    if (gWorld->setup->level == LEVEL_D_PHNX) {
        for (int i = 0; i < 2; i++) {
            for (int k = 0; k < 4; k++) digits[i][k] = 0;
            unk_A50[i] = 0;
            unk_A58[i] = 0;
        }
    }
    title.Reset();
    subtitle.Reset();
}

DinkMeters::~DinkMeters()
{
    int count = 3;
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) count = 2;
    if (gWorld->setup->level == LEVEL_D_ARENA) count = 1;
    for (int i = 0; i < count; i++) {
        EffectHandle__Release((int)meters[i].fill);
        EffectHandle__Release((int)meters[i].frame);
        EffectHandle__Release((int)meters[i].icon);
        meters[i].fill = 0;
        meters[i].frame = 0;
        meters[i].icon = 0;
        meters[i].label.Clear();
    }
    if (gWorld->setup->level == LEVEL_D_PHNX) {
        for (int i = 0; i < 2; i++) {
            for (int k = 0; k < 4; k++) {
                if (digits[i][k]) {
                    EffectHandle__Release((int)digits[i][k]);
                    digits[i][k] = 0;
                }
            }
        }
    }
    title.Clear();
    subtitle.Clear();
}
