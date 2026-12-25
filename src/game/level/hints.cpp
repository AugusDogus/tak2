// The hints on the screen: which one is shown, for how long, and how often each may appear.
#include "game/functions.h"
#include "game/events.h"
#include "game/level.h"
#include "game/world.h"

enum { kCustomHint = 9 };               // stands for any text that is not in the table

extern "C" {
// Texts of the hints. The characters @ + * ^ { ] [ are the pictures of the buttons.
const char* kHintTexts[HintTable::kNumHints] = {
    "",
    "Press    @    to ride",
    "Press    @    to activate",
    "Press    @    to activate",
    "Press    @    to place tiki",
    "Press    @    to carry sheep",
    "Press    @    to carry barrel",
    "Press    @    to drop barrel",
    "Not available in this demo",
    "CUSTOM HINT",
    "Hold    @    to swing, and    +    to jump",
    "Press    +    to jump",
    "You need more mana to use this powerup!",
    "You cannot use that powerup at this time!",
    "You need the tiki for this shrine.",
    "Press    @    to activate shrine with Tiki.",
    "You cannot pick up a magically spawned item.",
    "Press    @    to become an animal",
    "Press    @    to push",
    "Press    @    to climb",
    "Press    @    to use Alchemy",
    "Press    +    to throw Jibolba",
    "Press       [         to put Jibolba away",
    "Use the Control Stick to steer Jibolba",
    "Press    +    to bite",
    "Press    +    to bite, or    @    to put to sleep",
    "Welcome to Tak's Dreamworld!",
    "Find the Rift to Exit back to reality",
    "Press    *    to attack",
    "Follow the Dream Juju",
    "Press    +    to Jump",
    "Collect Juju Spheres for Mana",
    "Hold down         {          to use mana and run fast",
    "Press     +     twice to Double Jump",
    "Destroy training dummies to advance",
    "Press    +    twice then hold     +     to glide     ",
    "Press    ^    to throw.",
    "Destroy Nightmares and Tentacle Towers",
    "Jump through Dream Rift to complete level",
    "Welcome to the River Run!",
    "Duck, Jump, and Avoid Obstacles",
    "Press    *    to duck",
    "Press    ^    to dismount",
    "Press    @    to push tree over",
    "Press    @    to shake tree",
    "Press    @    to perform acorn frenzy",
    "Press    @    to choose the Eagle Spirit Animal",
    "Press    @    to choose the Jaguar Spirit Animal",
    "Press    @    to choose the Dragon Spirit Animal",
    "Press    @    to choose the Piranha Spirit Animal",
    "Press    @    to use the telescope",
    "Jump on the boar to ride while you're stinky!",
    "Press    *    to hurry the boar,    +    to jump off",
    "Press    ^    to grapple with the bolas",
    "Juju Run: Hold down        {",
    "Big Juju Damage:        {        plus    *    or    ^    ",
    "Juju Kick: Double jump then        {        and    *    ",
    "Juju Slam:        {        plus    *   , then    ^   ",
    "Juju Bolas:        {        plus    *    ",
    "Extra Health!",
    "Juju Bolts:        {        plus    *   , then    @    ",
    "Juju Flea Attack:     ]     for flea, then        {        plus    +    ",
    "Press    *    to shoot, and    @   to exit",
    "Press and hold    +    to glide",
    "Press    *    to grapple to dragonflies",
    "Press    *    to push",
    "Press    *    to charge",
};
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
            HintTable__Show(self, 0, 0.0f, 0);
        }
    }
}

// Shows a hint, or takes it away with hint 0. Does nothing in the main menu, during a cutscene, and while the current
// hint is locked. The number of times that a hint with a limit was shown is remembered in the persistent data.
void HintTable__Show(HintTable* self, int hint, float seconds, int locked) {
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
            self->hints[hint].count = CPersistentData__GetInt(&gGame->persistentData, name);
            self->hints[hint].loaded = 1;
        }
        if (self->hints[hint].count >= self->hints[hint].maxCount) return;
        self->hints[hint].count++;
        CPersistentData__SetInt(&gGame->persistentData, name, self->hints[hint].count);
    }
    if (!hint) {
        gWorld->hud->CloseHintBox();
    } else {
        PauseMenu__OpenHintBox(gWorld->hud, kHintTexts[hint]);
        CEventDispatcher__Send(&gEvents, EVENT_TO_LEVEL | EVENT_HINT_SHOWN, &hint, 0, 0);
    }
    self->timeLeft = seconds;
    self->locked = locked;
}

// Shows any text as a hint.
extern "C" void HintTable__ShowCustom(HintTable* self, float seconds, const char* text, int locked) {
    if (self->locked) return;
    self->current = kCustomHint;
    PauseMenu__OpenHintBox(gWorld->hud, text);
    self->timeLeft = seconds;
    self->locked = locked;
}

// Takes the current hint away, also a locked one.
extern "C" void HintTable__Clear(HintTable* self) {
    self->current = 0;
    self->locked = 0;
    gWorld->hud->CloseHintBox();
}
