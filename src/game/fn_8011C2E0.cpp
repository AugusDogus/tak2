#include "port/types.h"
struct Level { S32 f0, id; };
struct Game { char p0[0x3a0]; GP(Level) level; };
struct Models { char p0[0xd4]; };
struct Player {
    char p0[0x21c]; F32 health; char p220[0x32c - 0x220]; S32 state; char p330[0x364 - 0x330]; S32 f364;
    char p368[0x5fe0 - 0x368]; Models models;
};
struct Rec { U32 flags; char p4[0xcc]; };
struct Slot { F32 amount; U32 flags; S32 x; };
struct Inv {
    char p0[0x18]; Slot slots[33]; GP(Rec) recs; char p1a8[0x10]; S32 cur; U32 curMask; char p1c0[0x5c]; GP(Player) owner;
    bool Has(int i, U32 m) { bool ok = false; if (slots[i].amount > 0.0f && (!m || (slots[i].flags & m))) ok = true; return ok; }
};
struct Hud { char p0[0x516c]; char hints[4]; };
extern "C" {
extern GP(Game) gWorld;            // game globals
extern GP(Hud) gGame;             // HUD
extern char gEvents[];              // message hub
int fn_8011A0B8(Models*, int);           // is the inventory slot unlocked
int fn_8011A670(int);                    // power id of inventory slot i
void fn_801CA8D4(void*, int, void*, void*);
void AvatarStopLoopSfx(Player*, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
void fn_80117BD8(Player*, int, int);
void CGameMgr_ShowHint(char*, int, float, int);   // button hint
}
// Select power `id` (with variant mask) on the player's power set p. Fails (0) when the power has no charges left
// (count p+0x18 + id * 12, variant bits next to it) or its inventory slot is locked. Unless `keep`, the charge of
// the power being left is returned when its table flag 2 is set; the new power's charge is taken. Then the change is
// announced (message 0x20101 except in level 0x17), the player plays the switch animation, and powers 9..12 show
// their button hints (power 10 also starts its effect).
extern "C" int fn_8011C2E0(Inv* p, int id, U32 mask, int keep)
{
    if (id == p->cur && (!mask || mask == p->curMask)) return 1;
    if (id && !p->Has(id, mask)) return 0;
    if (id != p->cur) {
        if (id == 0) {
            if (!fn_8011A0B8(&p->owner->models, 0)) return 0;
        } else {
            int i;
            for (i = 0; i <= 16; i++) {
                if (fn_8011A670(i) == id) {
                    if (!fn_8011A0B8(&p->owner->models, i)) return 0;
                    break;
                }
            }
            if (i == 17) return 0;
        }
    }
    if (!keep) {
        if (p->recs[p->cur].flags & 2) {
            p->slots[p->cur].amount += 1.0f;
            p->slots[p->cur].flags |= p->curMask;
        }
    }
    if (id) {
        p->slots[id].amount -= 1.0f;
        p->slots[id].flags &= ~mask;
    }
    p->cur = id;
    p->curMask = mask;
    if (gWorld->level->id != 0x17)
        fn_801CA8D4(gEvents, 0x20101, &p->cur, p);
    AvatarStopLoopSfx(p->owner, 0);
    if (p->owner->state == 7)
        CAvatar_StartAnimation(p->owner, 0x600, 1, 1, 0, 1);
    else
        CAvatar_StartAnimation(p->owner, 0x100, 1, 1, 0, 1);
    switch ((U32)p->cur) {
    case 10:
        fn_80117BD8(p->owner, 0x3e8001d, 0x2524);
        p->owner->f364 = 1;
        CGameMgr_ShowHint(gGame->hints, 0x3f, 3.0f, 1);
        break;
    case 9:
        CGameMgr_ShowHint(gGame->hints, 0x41, 3.0f, 1);
        break;
    case 12:
        CGameMgr_ShowHint(gGame->hints, 0x42, 3.0f, 1);
        break;
    case 11: {
        float health = p->owner->health;
        if (gWorld->level->id != 0x22 || health > 1.0f)
            CGameMgr_ShowHint(gGame->hints, 0x40, 3.0f, 1);
        break;
    }
    }
    return 1;
}
