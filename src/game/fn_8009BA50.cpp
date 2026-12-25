#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Prop;
// Blast message: who set it off, where, inner and outer radius, power.
struct Blast {
    S32 kind, who;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
    Blast() { kind = 0; who = -1; }
};
struct Camera;
struct BlastDef {                        // part of an item definition
    char p0[8];
    F32 power, radius;
    char p10[0x28 - 0x10];
    GP(char) effect;
    char p2c[0x40 - 0x2c];
    GP(char) sound;
};
struct ItemBase { char pad[0x48]; VS1(a) virtual S32 Kind(); };
struct Item : ItemBase { char p4c[0x78 - 0x4c]; BlastDef blast; };
struct Game { char p0[0x20]; char items[1]; };
extern "C" {
extern GP(Game) gWorld;            // game globals
extern GP(Camera) gCameraMgr;          // camera manager
extern char gEvents[];              // message hub
Item* fn_800869D8(void*, int);           // item definition by index
int Sfx_Play3DAtPos(const char*, Vec3f*, int);    // sound at position
void CEventDispatcher_Send(void*, int, int, Prop*, int);
void CEventDispatcher_SendTo(void*, int, Prop*, Prop*, void*);
void fn_801CA8D4(void*, int, Blast*, Prop*);
void fn_80215348(float, float, float, float, float, Camera*, Vec3f);   // camera shake
void CActor_MarkForDeath(Prop*, float);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
struct PropDef { char p0[0x4c]; S32 item; };
struct PropBase { char p0[0x30]; VS8(a) VS3(b) virtual void Hide(int); };
struct Prop : PropBase {
    Vec3f pos;
    char p40[0x5cc - 0x40];
    GP(void) holder;
    char p5d0[4];
    S32 owner;
    char p5d8[4];
    GP(PropDef) def;
    char p5e0[0x608 - 0x5e0];
    S32 armed;
    F32 fuse;
};
// Thrown jar goes off. When its item definition is of kind 1: its sound and effect plus two generic ones, and
// unless `quiet` a camera shake before and after and the blast message 0xb0015 (radius and power from the
// definition). Then the object is cleared (message 0x10023, its holder told with 0xa0006), hidden and removed
// after 2 seconds.
extern "C" int fn_8009BA50(Prop* o, int quiet)
{
    if (o->def && o->def->item != -1) {
        Item* item = fn_800869D8(gWorld->items, o->def->item);
        if (item && item->Kind() == 1) {
            BlastDef* def = &item->blast;
            if (!quiet)
                fn_80215348(0.5f, 0.4f, 20.0f, 5.0f, 15.0f, gCameraMgr, o->pos);
            Sfx_Play3DAtPos(def->sound, &o->pos, 0);
            ParticleEffect_Spawn(def->effect, &o->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            ParticleEffect_Spawn("napefire", &o->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            ParticleEffect_Spawn("napejar_explode", &o->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            PORT_TEMP0(Blast, b);
            b.kind = 5;
            b.who = o->owner;
            b.pos = o->pos;
            b.half = def->radius * 0.5f;
            b.radius = def->radius;
            b.power = def->power;
            b.on = 1;
            if (!quiet) {
                fn_801CA8D4(gEvents, 0xb0015, &b, o);
                fn_80215348(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, o->pos);
            }
        }
    }
    o->armed = 0;
    o->fuse = 0.0f;
    CEventDispatcher_Send(gEvents, 0x10023, 0, o, 0);
    if (o->holder)
        CEventDispatcher_SendTo(gEvents, 0xa0006, o, o, o->holder);
    o->Hide(1);
    CActor_MarkForDeath(o, 2.0f);
}
