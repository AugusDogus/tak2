// Tables of the menus: the characters of the Dinky Games and the entries of "Art and Music". The file is only a part of the unit.
#include "game/functions.h"
#include "game/level.h"
#include "game/main_menu.h"
#include "game/menu.h"

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants.
// Their code is a guess; it could have drawn the pictures before the main menu.
void Splash__Dropped1(MenuItem* item) {
    item->SetColor(0.35f, 0.75f, 0.9f, 0.5f);
    item->SetScale(1.0f, 1.0f);
    item->SetPos(256.0f, 224.0f);
}

void Splash__Dropped2(MenuItem* item) {
    item->SetScale(1.0f, 1.0f);
    item->SetPivot(0.5f, 0.5f);
}

void Splash__Dropped3(MenuItem* item) {
    item->SetScale(1.0f, 1.5f);
    item->SetSize(512.0f, 448.0f);
    item->SetPivot(0.5f, 0.5f);
}

void Splash__Dropped4(MenuItem* item) {
    item->SetScale(1.0f, 1.0f);
    item->SetPivot(0.5f, 0.5f);
}

void Splash__Dropped5(MenuItem* item) {
    item->SetPivot(0.5f, 0.5f);
    item->SetScale(1.0f, 1.0f);
}

void Splash__Dropped6(MenuItem* item) { item->SetPivot(0.5f, 0.5f); }


extern "C" {
DinkyCharacter gDinkyCharacters[DinkyTemple::kNumCharacters] = {
    { 1, 339, 343 },
    { 2, 340, 344 },
    { 3, 341, 345 },
    { 4, 342, 346 },
    { 5, 352, 353 },
    { 6, 355, 356 },
    { 7, 357, 358 },
    { 8, 359, 360 },
};

SoundTest kMusicTests[kNumMusicTests] = {
    { "Tak's Dream Music", "ST1N1" },
    { "Wetstone Lake Music", "ST1D1" },
    { "Bedlam Falls Music", "ST1RR1" },
    { "Dream's Return Music", "ST1N2" },
    { "Greenheart Forest Music", "ST1D2" },
    { "Tower Approach Music", "ST1N3" },
    { "Gloomleaf Swamp Music", "ST1D3" },
    { "Woody Arena Music", "Arena" },
    { "Silverfin River Music", "ST1RR2" },
    { "Pandemonium Gates Music", "ST1N4" },
    { "Skyrock Crater Music", "Plntrm1A" },
    { "Planetarium Music", "Plntrm1B" },
    { "The Dream Guardian Music 1", "BOSS_DG1" },
    { "The Dream Guardian Music 2", "BOSS_DG2" },
    { "Pachyderm Shrine Music", "AnmlTmpl" },
    { "Gyre Mountain Music", "St2RAa" },
    { "Hotfoot Springs Music", "St2RAb" },
    { "The Wanderlands Music", "ANMLPZZL" },
    { "Rift River Music", "ST2RR3" },
    { "Dream Fortress Music", "BOSS_PN" },
    { "Tlaloc's Sanctuary Music 1", "BOSS_TL1" },
    { "Tlaloc's Sanctuary Music 2", "BOSS_TL2" },
    { "Tlaloc's Sanctuary Music 3", "BOSS_TL3" },
    { "Dinky Games Music 1", "dink_01" },
    { "Dinky Games Music 2", "dink_02" },
    { "Dinky Games Music 3", "dink_03" },
    { "Dinky Games Music 4", "dink_04" },
    { "Dinky Games Music 5", "dink_05" },
    { "Dinky Games Music 6", "dink_06" },
    { "Dinky Games Music 7", "dink_07" },
    { "Dinky Games Music 8", "dink_08" },
    { "Dinky Games Music 9", "dink_09" },
    { "Dinky Games Music 10", "dink_10" },
};

SoundTest kSoundTests1[kNumSoundTests1] = {
    { "Tak Day Respawn", "Tak_day_respawn" },
    { "Bear Trampoline", "Bear_trampoline" },
    { "Beaver", "Beaver" },
    { "Bees", "Bees" },
    { "Frogs", "Frogs" },
    { "Squirrel", "Squirrel" },
    { "Juju Kick", "Kung_lau" },
};

SoundTest kSoundTests2[kNumSoundTests2] = {
    { "Tak Night Respawn", "Tak_night_respawn" },
    { "Shaman", "Shaman" },
    { "Woodies", "Woodies" },
    { "Imps", "Imps" },
    { "Nightmare World", "Nightmare_world" },
    { "Exploding", "Explode" },
};
}
