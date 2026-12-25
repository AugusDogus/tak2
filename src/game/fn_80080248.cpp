#include "port/types.h"
struct V3i { S32 x, y, z; };
struct State { S32 d[15]; };
struct Rec { F32 t0, t1, t2; V3i prev; S32 pad18[2]; S32 owner; S32 pad24; S32 carrier; State st; F32 floor;
    U32 dead : 1; U32 hit : 1; U32 moving : 1; U32 landed : 1; };
struct Model { char pad0[0x10]; F32 radius; };
struct Def { char pad0[0x10]; F32 shadow; char pad14[0xc]; S32 effect; };
struct KindBase { S32 type; GP(Model) model; char pad8[0x40]; virtual void v0(); virtual int Mode(); };
struct Kind : KindBase { char pad4c[0x2c]; Def def; };
struct World { char pad0[0x1be8]; S32 shadowTex; };
struct Actor { char pad0[0x108]; S32 id; };
struct Obj {
    char pad0[0x28];
    GP(Actor) source;        // +0x28
    char pad2c[8];
    char pos[0xc];        // +0x34
    char rot[0x24];       // +0x40
    char vel[0xc];        // +0x64
    char pad70[0x34c - 0x70];
    GP(GP(Kind)) kind;          // +0x34c
    char pad350[0x10];
    F32 t0, t1, t2;     // +0x360
    GP(Def) def;             // +0x36c
    S32 effect;           // +0x370
    GP(Actor) owner;         // +0x374
    State st;             // +0x378
    S32 shadow;           // +0x3b4
    V3i prev;             // +0x3b8
    GP(Actor) carrier;       // +0x3c4
    char pad3c8[0x41c - 0x3c8];
    F32 floor;          // +0x41c
    char pad420[0x44c - 0x420];
    S32 dead, hit, moving, landed;   // +0x44c
};
extern "C" {
extern GP(char) gShadows;
extern GP(World) gWorld;
int fn_800846A0(Obj*, Rec*, int);
Actor* fn_802A5D44(int);
int Render__CreateProjectedObject(char*, int, char*, char*, float, float, int, int, int, float, float, float, float, float);
int fn_802E8454(char*, int, float);
int ParticleEmitter_Create(int, char*, char*, int, int, int, int, int, int);
int fn_8008020C(Obj*);
}
// Save (save != 0) or restore the projectile state record; restoring relinks owner/carrier by id
// and rebuilds the definition, shadow and model (owns its literals).
extern "C" void fn_80080248(Obj* o, Rec* r, int save)
{
    r = (Rec*)((char*)r + fn_800846A0(o, r, save));
    if (save) {
        r->t0 = o->t0;
        r->t1 = o->t1;
        r->t2 = o->t2;
        r->prev = o->prev;
        r->owner = 0;
        r->carrier = 0;
        r->st = o->st;
        r->floor = o->floor;
        r->dead = o->dead;
        r->hit = o->hit;
        r->moving = o->moving;
        r->landed = o->landed;
        if (o->owner) r->owner = o->owner->id;
        if (o->carrier) r->carrier = o->carrier->id;
    } else {
        o->t0 = r->t0;
        o->t1 = r->t1;
        o->t2 = r->t2;
        o->prev = r->prev;
        o->st = r->st;
        o->floor = r->floor;
        o->dead = r->dead;
        o->hit = r->hit;
        o->moving = r->moving;
        o->landed = r->landed;
        o->owner = 0;
        o->carrier = 0;
        if (r->owner) o->owner = fn_802A5D44(r->owner);
        o->source = o->owner;
        if (r->carrier) o->carrier = fn_802A5D44(r->carrier);
        Kind* k = *o->kind;
        Def* d = 0;
        if (k->Mode() == 1) d = &k->def;
        o->def = d;
        o->effect = 0;
        o->shadow = 0;
        if (d->shadow != 0.0f) {
            float rad = k->model->radius + k->model->radius;
            o->shadow = Render__CreateProjectedObject(gShadows, gWorld->shadowTex, o->pos, o->rot, rad, rad, 0, 0, 0, 5.0f, 20.0f, 25.0f, 0.0f, 0.06f);
            fn_802E8454(gShadows, o->shadow, 0.8f);
        }
        if (o->def->effect)
            o->effect = ParticleEmitter_Create(o->def->effect, o->pos, o->vel, 0, 0, 0, 0, 0, -1);
    }
    fn_8008020C(o);
}
