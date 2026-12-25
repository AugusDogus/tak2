#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_80051B70(char* hud);                 // hide the catapult HUD of a player
void fn_80051848(char* hud);                 // show the catapult HUD of a player
char* fn_8010F250(char* p);                  // a player pad
int CActor_StartAnimation(char*, int, int, int, int); // play animation
}
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_80051B70(char* hud);                 // hide the catapult HUD of a player
void fn_80051848(char* hud);                 // show the catapult HUD of a player
char* fn_8010F250(char* p);                  // a player's pad
int CActor_StartAnimation(char*, int, int, int, int); // play animation
extern GP(char) gWorld;                   // game globals
}
struct LevelInfo { S32 pad; S32 level; };
struct PGlobals { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } int Level() { return info->level; } };
// Hands the catapult to player `who` (+0x2adc; 2 or more = nobody): the previous rider's HUD is hidden (not in level
// 0x25) and the release animation 0x500 played; the new rider's pad (+0x42c, +0x430 flag) is looked up, its HUD
// shown and the mount animation 0x400 played.
extern "C" void fn_800E3D24(char* o, unsigned who)
{
    unsigned cur = F(U32, o, 0x2adc);
    if (cur <= 1) {
        if (((PGlobals*)gWorld)->Level() != 0x25) fn_80051B70(F(GP(char), ((PGlobals*)gWorld)->Get(cur), 0x60fc));
        CActor_StartAnimation(o, 0x500, 0, 0, 0);
    }
    F(U32, o, 0x2adc) = who;
    if (who <= 1) F(GP(char), o, 0x42c) = fn_8010F250(((PGlobals*)gWorld)->Get(who));
    else F(GP(char), o, 0x42c) = 0;
    F(S32, o, 0x430) = F(GP(char), o, 0x42c) != 0;
    cur = F(U32, o, 0x2adc);
    if (cur <= 1) {
        if (((PGlobals*)gWorld)->Level() != 0x25) fn_80051848(F(GP(char), ((PGlobals*)gWorld)->Get(cur), 0x60fc));
        CActor_StartAnimation(o, 0x400, 0, 0, 0);
    }
}

