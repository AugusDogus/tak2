#include "port/types.h"
#include "math/vec.h"
#include "game/alloc.h"
struct Model { char p0[0x104]; U32 flags; };
struct Mind { char p0[0x1b8]; S32 mode; };
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[0x10c - 0x84];
    U32 flags;
    char p110[0x1fc - 0x110];
    S32 kind;
    char p200[0x32c - 0x200];
    S32 state;
    char p330[0x5bf8 - 0x330];
    GP(Mind) mind;
    const Vec3f& Pos() const { return pos; }
};
struct Script { char p0[0xc8]; GP(Actor) self; };
// Query answered by message 0x10000: nearest object to pos.
struct NearQ { Vec3f pos; F32 radius; GP(Actor) best; };
extern "C" {
extern F32 lbl_803D527C[];          // current time
extern S32 lbl_803909A8[], lbl_803909F8[], lbl_80390A20[], lbl_80390A3C[];   // target type lists
extern char gEvents[];           // message dispatcher
char* ts_PopString(void*, void*, S32*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
int ActorTypeIdFromName(const char*);                              // type id by name, -1 if none
Actor* fn_8002F040(S32*, int, void*, void*, int);           // best target of the listed types
int strcasecmp(const char*, const char*);                 // strcmp
int strcmp(const char*, const char*);                 // string compare (case-insensitive?)
void CEventDispatcher_Send(void*, int, void*, void*, int);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
}

// Script: periodically acquire a target. Args: type name, two enable flags, next-check time,
// delay, current target, object to exclude, max distance^2, max height difference, near
// distance^2. Returns target, next-check time, and whether a valid target was flagged.
extern "C" void Animal__CheckForActor(Script* a, void* b) {
    int ok = 0;
    S32 own;
    char* name = ts_PopString(a, b, &own);
    int en1 = ts_PopInt(a, b);
    int en2 = ts_PopInt(a, b);
    float next = ts_PopFloat(a, b);
    float delay = ts_PopFloat(a, b);
    int cur = ts_PopInt(a, b);
    Actor* excl = PORT_PTR(Actor, ts_PopInt(a, b));
    Actor* tgt = PORT_PTR(Actor, cur);
    float maxD2 = ts_PopFloat(a, b);
    float maxDy = ts_PopFloat(a, b);
    float nearD2 = ts_PopFloat(a, b);
    Actor* self = a->self;

    if ((en1 & en2) && !(lbl_803D527C[0] < next)) {
        next = lbl_803D527C[0] + delay;
        S32* list = 0;
        int count;
        int nearest = 0;
        S32 id = ActorTypeIdFromName(name);
        if (id != -1) {
            tgt = fn_8002F040(&id, 1, self, excl, 1);
        } else if (strcasecmp(name, "avatar") == 0) {
            nearest = 1;
        } else if (strcmp(name, "beetargets") == 0) {
            list = lbl_803909A8;
            count = 0x14;
        } else if (strcmp(name, "acornstorm") == 0) {
            list = lbl_803909F8;
            count = 10;
            nearest = 1;
        } else if (strcmp(name, "stinktarget") == 0) {
            list = lbl_80390A20;
            count = 7;
            nearest = 1;
        } else if (strcmp(name, "boartarget") == 0) {
            list = lbl_80390A3C;
            count = 6;
            if (!(self->model->flags & 0x800)) count = 5;
        }
        if (list || nearest) {
            if (list) tgt = fn_8002F040(list, count, self, excl, 1);
            if (nearest) {
                NearQ q;
                q.best = 0;
                q.radius = 100000.0f;
                q.pos = self->pos;
                CEventDispatcher_Send(gEvents, 0x10000, &q, self, 0);
                Actor* o = q.best;
                if (o == excl) {
                    q.best = 0;
                } else if (self->kind == 0x18) {
                    if (o->state == 7) q.best = 0;
                    if (o->mind->mode == 0xb) q.best = 0;
                } else if (self->kind == 0x1a) {
                    if (o->mind->mode == 0xc) q.best = 0;
                }
                if (q.best) {
                    if (!tgt) {
                        tgt = q.best;
                    } else {
                        Vec3f d1 = q.best->Pos() - self->Pos();
                        float s1 = (d1 * d1).Ref().Sum();
                        Vec3f d2 = tgt->Pos() - self->Pos();
                        if (!(s1 >= (d2 * d2).Ref().Sum())) tgt = q.best;
                    }
                }
            }
        }
        if (tgt) {
            Vec3f d = tgt->Pos() - self->Pos();
            float dist2 = (d * d).Ref().Sum();
            if (!(dist2 > maxD2) && !(__builtin_fabsf(tgt->Pos().y - self->Pos().y) > maxDy)) {
                tgt->flags |= 0x20000;
                ok = 1;
            }
            if (!ok) tgt = 0;
            if (!(dist2 >= nearD2)) next = 0.0f;
        }
    }
    if (own && name) delete[] name;
    ts_PushInt(a, b, (int)tgt);
    ts_PushFloat(a, b, next);
    ts_PushInt(a, b, ok);
}
