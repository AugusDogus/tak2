// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_804056A0;               // tunables
void fn_80068070(void*, const char*, const char*);   // out a2=4   tunables file path of a section
void fn_8016BA98(void*);
void fn_801C1D78(void*, const char*);
void fn_801C211C(void*, const char*, const char*);
void fn_801C239C(void*, const char*);
int fn_801C26E8(void*, const char*, const char*, void*, int, int, int, int);            // int tunable
int fn_801C2AE0(void*, const char*, const char*, F32*, int, int, int, int, float);      // float tunable
}
// state-machine slots, each points at one of the state objects of the ride
struct Slots {
    GP(char) slot0; GP(char) slot1;
    char p1[0x28];
    GP(char) slot12; GP(char) slot13;    // +0x30
    char p2[0x40];
    GP(char) slot30; GP(char) slot31;    // +0x78
    char p3[0x64];
    GP(char) slot57;                     // +0xe4
};
struct State {
    char pad[4];
    VS8(a) VS8(b) VS8(c) VS5(d) virtual void Setup();
};
struct Ride : State {
    Slots slots;                         // +8
    char ground[0x10], air[0x10], idle[0x10], turbo[0x10], drift[0x900];
    S32 adrenalineMax;                   // +0xa30
    F32 adrenalineDrain, driftSpeed, xa3c;
    S32 feather2, feather3, feather4, xa4c;
    F32 turboMultiplier;                 // +0xa50
};
// Initialise the snowboard ride state (s): the "snow" tunables are loaded from their file and seven values
// registered with their defaults (turbo speed multiplier 0.2, adrenaline maximum 20000 and drain 0.2, drift speed
// 2.5, feather multipliers 8000 / 16000 / 32000); then the state's setup virtual and reset run and the state-machine
// slots at s+8 are pointed at the state objects.
extern "C" void fn_8016B868(Ride* s)
{
    char path[0x80];
    fn_80068070(lbl_80404F64, path, "snow");
    fn_801C1D78(lbl_804056A0, "snow");
    fn_801C211C(lbl_804056A0, "snow", path);
    s->turboMultiplier = 0.2f;
    fn_801C2AE0(lbl_804056A0, "snow", "turboSpeedMultiplier", &s->turboMultiplier, 0, 0, -1, 0, 1.0f);
    s->adrenalineMax = 20000;
    fn_801C26E8(lbl_804056A0, "snow", "adrenalineMaxScore", &s->adrenalineMax, 0, 0, -1, 0);
    s->adrenalineDrain = 0.2f;
    fn_801C2AE0(lbl_804056A0, "snow", "adrenalineDrainPerSecond", &s->adrenalineDrain, 0, 0, -1, 0, 1.0f);
    s->driftSpeed = 2.5f;
    fn_801C2AE0(lbl_804056A0, "snow", "driftSpeed", &s->driftSpeed, 0, 0, -1, 0, 1.0f);
    s->feather2 = 8000;
    fn_801C26E8(lbl_804056A0, "snow", "featherMultiplier2", &s->feather2, 0, 0, -1, 0);
    s->feather3 = 16000;
    fn_801C26E8(lbl_804056A0, "snow", "featherMultiplier3", &s->feather3, 0, 0, -1, 0);
    s->feather4 = 32000;
    fn_801C26E8(lbl_804056A0, "snow", "featherMultiplier4", &s->feather4, 0, 0, -1, 0);
    fn_801C239C(lbl_804056A0, "snow");
    fn_801C1D78(lbl_804056A0, "snow");
    s->Setup();
    fn_8016BA98(s);
    Slots* c = &s->slots;
    c->slot57 = s->ground;
    c->slot12 = s->air;
    c->slot13 = s->air;
    c->slot0 = s->idle;
    c->slot1 = s->idle;
    c->slot30 = s->turbo;
    c->slot31 = s->drift;
}
