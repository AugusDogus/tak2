// The texts of the hints, and the constructor of HintTable: how often each hint may be shown.
#include "game/functions.h"
#include "game/level.h"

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

HintTable::HintTable()
{
    memset(hints, 0, sizeof(hints));
    hints[1].maxCount = 4;
    hints[10].maxCount = 6;
    hints[5].maxCount = 30;
    hints[6].maxCount = 30;
    hints[21].maxCount = 6;
    hints[23].maxCount = 6;
    hints[51].maxCount = 20;
    hints[52].maxCount = 6;
    hints[63].maxCount = 3;
    hints[64].maxCount = 3;
    hints[65].maxCount = 3;
    hints[66].maxCount = 3;
    locked = 0;
    timeLeft = 0.0f;
    current = 0;
}
