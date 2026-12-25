#include "port/types.h"
#include "math/vec.h"
struct Pickup;
struct Player { char p0[0x21c]; F32 health; };
struct Game {
    char p0[0x3dc];
    GP(Player) players[2];
    U32 count;           // 0x3e4
    Player* Get(unsigned i) { return i < count ? (Player*)players[i] : 0; }
};
extern "C" {
extern GP(Game) gWorld;
extern S32 lbl_80405F88;                 // random seed
void fn_8009A874(Pickup*, int);
void fn_8009C0C4(Pickup*, float);
Pickup* fn_8009C264(int kind, void* arg, U32 w);     // spawn a pickup
float RandRange(S32* seed, float lo, float hi);   // random float in a range
int fn_801E4CF0(Pickup* o, float f);
int fn_8020BE38(Pickup*);
}
struct Pickup { char p0[0x64]; Vec3f vel; };
// Drops a pickup: kind 0..3 spawns pickup class 3 / 4 / 5 / 1; kind -1 decides by the first player's health
// (+0x21c): a health pickup (kind 0) with a chance of 0.2 below 25%, 0.15 below 50%, 0.1 below 74%, otherwise the
// common kind 1. The new pickup gets the launch velocity (+0x64), its timer f and a 0.1 delay.
extern "C" void fn_8009BF00(void* arg, Vec3f* vel, U32 w, int kind, float f)
{
    Player* pl = gWorld->Get(0);
    if (kind == -1) {
        float chance;
        if (pl->health < 0.25f) chance = 0.2f;
        else if (pl->health < 0.5f) chance = 0.15f;
        else if (pl->health < 0.74f) chance = 0.1f;
        else chance = 0.0f;
        float r = RandRange(&lbl_80405F88, 0.0f, 1.0f);
        kind = 1;
        if (r < chance) kind = chance == 0.0f;
    }
    int cls;
    switch (kind) {
    case 0: cls = 3; break;
    case 1: cls = 4; break;
    case 2: cls = 5; break;
    case 3: cls = 1; break;
    default: return;
    }
    Pickup* p = fn_8009C264(cls, arg, w);
    if (p) {
        p->vel = *vel;
        fn_8009C0C4(p, f);
        fn_8009A874(p, 0);
        fn_8020BE38(p);
        fn_801E4CF0(p, 0.1f);
    }
}
