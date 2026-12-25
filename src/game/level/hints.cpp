// The hints on the screen: which one is shown, for how long, and how often each may appear.
#define OWNS_800554B4
#include "game/functions.h"
#include "game/events.h"
#include "game/level.h"
#include "game/world.h"

enum { kCustomHint = 9 };               // stands for any text that is not in the table

extern "C" {
extern const char* lbl_8039A420[HintTable::kNumHints];      // texts of the hints

void CGameMgr__ShowHint(HintTable* self, int hint, float seconds, int locked);
}

HintTable::~HintTable() {}

// Counts down the delays of the hints and the time of the current one, which goes away at 0.
extern "C" void HintTable__Update(HintTable* self, float dt) {
    if (dt == 0.0f) return;
    for (int i = 0; i < HintTable::kNumHints; i++) {
        if (self->hints[i].delay > 0.0f) {
            self->hints[i].delay -= dt;
            if (self->hints[i].delay < 0.0f) self->hints[i].delay = 0.0f;
        }
    }
    if (self->timeLeft > 0.0f) {
        self->timeLeft -= dt;
        if (self->timeLeft <= 0.0f) {
            self->locked = 0;
            self->timeLeft = 0.0f;
            CGameMgr__ShowHint(self, 0, 0.0f, 0);
        }
    }
}

// Shows a hint, or takes it away with hint 0. Does nothing in the main menu, during a cutscene, and while the current
// hint is locked. The number of times that a hint with a limit was shown is remembered in the persistent data.
void CGameMgr__ShowHint(HintTable* self, int hint, float seconds, int locked) {
    int level = gWorld->setup->level;
    if (level == LEVEL_INTRO || level == -1) return;
    if (self->locked) return;
    if (gGame->cutscenePlayer->IsRunning()) return;
    if (self->hints[hint].delay > 0.0f) hint = 0;
    if (hint == self->current) return;
    self->current = hint;
    if (self->hints[hint].maxCount) {
        char name[16];
        sprintf(name, "Hint%d", hint);
        if (!self->hints[hint].loaded) {
            self->hints[hint].count = CPersistentData__GetInt((char*)&gGame->persistentData, name);
            self->hints[hint].loaded = 1;
        }
        if (self->hints[hint].count >= self->hints[hint].maxCount) return;
        self->hints[hint].count++;
        CPersistentData__SetInt(&gGame->persistentData, name, self->hints[hint].count);
    }
    if (!hint) {
        gWorld->hud->CloseHintBox();
    } else {
        PauseMenu__OpenHintBox(gWorld->hud, (int)lbl_8039A420[hint]);
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | EVENT_HINT_SHOWN, (int)&hint, 0, 0);
    }
    self->timeLeft = seconds;
    self->locked = locked;
}

// Shows any text as a hint.
extern "C" void HintTable__ShowCustom(HintTable* self, float seconds, const char* text, int locked) {
    if (self->locked) return;
    self->current = kCustomHint;
    PauseMenu__OpenHintBox(gWorld->hud, (int)text);
    self->timeLeft = seconds;
    self->locked = locked;
}

// Takes the current hint away, also a locked one.
extern "C" void HintTable__Clear(HintTable* self) {
    self->current = 0;
    self->locked = 0;
    gWorld->hud->CloseHintBox();
}
