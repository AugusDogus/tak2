#include "port/types.h"
#include "math/vec.h"
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
#include "game/vtab.h"
struct Contact;
struct Probe { char pad[4]; VS8(a) VS8(b) virtual S32 Flags(char*, Contact*, int); };   // +0x88
struct Player {
    char p0[0x34];
    Vec3f pos;            // +0x34
    Mtx33 rot;            // +0x40
    char p64[0x334 - 0x64];
    Vec3f localA;         // +0x334
    Vec3f worldA;         // +0x340
    Vec3f worldB;         // +0x34c
    Vec3f localB;         // +0x358
    char p364[0x408 - 0x364];
    GP(Probe) probe;      // +0x408
};
struct Contact { char p0[0x18]; GP(Player) a; };
extern "C" {
extern S32 lbl_80407084;                 // result: not handled
extern S32 lbl_80407090;                 // state flag that enables this handler
extern S32 lbl_80407094;                 // result: handled
int fn_80114794(Player* body, char* o, GP(Contact)* c, int a4, F32* t);   // in a3=1 out a5=1
int Contact__GetPlane(Contact*, Vec3f*, Vec3f*);   // out a2=3 a3=3
void fn_802C217C(Contact*, Vec3f*, Vec3f*, F32*, F32*);  // in a2=3 a3=3 out a4=1 a5=1
}
// Player contact response while hanging by the hands (only when the state object pl+0x408 reports flag
// lbl_80407090): push the player out of the contact along its normal by the penetration depth (+0.01) and recompute
// the two world hand points (pl+0x340 / +0x34c) from their body-space offsets (pl+0x334 / +0x358). Same scheme as
// fn_801438C0.
extern "C" S32 fn_80113F14(Player* pl, char* o, GP(Contact) c, int a4)
{
    S32 fl = pl->probe->Flags(o, c, a4);
    if (fl & lbl_80407090) {
        PORT_TEMP0(F32, t);
        PORT_TEMP0(F32, da);
        PORT_TEMP0(F32, db);
        PORT_TEMP0(Vec3f, p);
        PORT_TEMP0(Vec3f, nrm);
        if (!fn_80114794(pl, o, &c, a4, &t) || !Contact__GetPlane(c, &p, &nrm))
            return lbl_80407084;
        fn_802C217C(c, &p, &nrm, &da, &db);
        float push = 0.01f;
        if (pl == c->a) {
            Flip(nrm);
            if (!(t < 0.0f))
                push += (1.0f - t) * db;
            else
                push += db - t * da;
        } else {
            if (!(t < 0.0f))
                push += (1.0f - t) * da;
            else
                push += da - t * db;
        }
        pl->pos += nrm * push;
        pl->worldA = pl->localA * pl->rot + pl->pos;
        pl->worldB = pl->localB * pl->rot + pl->pos;
        return lbl_80407094;
    }
    return fl;
}
