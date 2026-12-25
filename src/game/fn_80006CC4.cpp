#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=3
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0,a1+0xc8=0x92500000,0x803D527C=0,0x925001fc=0x18,0x9263032c=7 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=0 PPC_AFTER=fn_801CA6EC:a3+0x10=0x92630000
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0,a1+0xc8=0x92500000,0x803D527C=0,0x925001fc=0x1a,0x92635bf8=0x92640000,0x926401b8=0xc PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=0 PPC_AFTER=fn_801CA6EC:a3+0x10=0x92630000
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0,a1+0xc8=0x92500000,0x803D527C=0,0x925001fc=5,0x92500034=0,0x92500038=0,0x9250003c=0,0x92630034=0x3f800000,0x92630038=0,0x9263003c=0 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=0 PPC_AFTER=fn_801CA6EC:a3+0x10=0x92630000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000,fn_80190D44=0 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000,fn_80190D44=1/0 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=1 PPC_AFTER=fn_801CA6EC:a3+0x10=0x92610000
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000,fn_80190D44=1/1/0 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=1 PPC_AFTER=fn_801CA6EC:a3+0=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0,a1+0xc8=0x92500000,0x803D527C=0,0x92500080=0x92650000,0x92650104=0x800 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000,fn_80190D44=1/1/1/0 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0 PPC_RETSEQ=fn_802AB650=1/1/0x92600000/0x92610000,fn_80190D44=1/1/1/1 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.5/1000/1000/1000 PPC_RET=fn_8002F040=0x92620000,fn_800875B8=0xffffffff,fn_80190C20=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D527C=0x447a0000 PPC_RETSEQ=fn_802AB650=1/1 PPC_RETFSEQ=fn_802AB6B8=1.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000 PPC_RETSEQ=fn_802AB650=1/0
// ppcdiff-run: PPC_CMPVALS=1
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
extern char lbl_803D5340[];           // message dispatcher
char* fn_802AB73C(void*, void*, S32*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
int fn_800875B8(const char*);                              // type id by name, -1 if none
Actor* fn_8002F040(S32*, int, void*, void*, int);           // best target of the listed types
int fn_80190C20(const char*, const char*);                 // strcmp
int fn_80190D44(const char*, const char*);                 // string compare (case-insensitive?)
void fn_801CA6EC(void*, int, void*, void*, int);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
}

// Script: periodically acquire a target. Args: type name, two enable flags, next-check time,
// delay, current target, object to exclude, max distance^2, max height difference, near
// distance^2. Returns target, next-check time, and whether a valid target was flagged.
extern "C" void fn_80006CC4(Script* a, void* b) {
    int ok = 0;
    S32 own;
    char* name = fn_802AB73C(a, b, &own);
    int en1 = fn_802AB650(a, b);
    int en2 = fn_802AB650(a, b);
    float next = fn_802AB6B8(a, b);
    float delay = fn_802AB6B8(a, b);
    int cur = fn_802AB650(a, b);
    Actor* excl = PORT_PTR(Actor, fn_802AB650(a, b));
    Actor* tgt = PORT_PTR(Actor, cur);
    float maxD2 = fn_802AB6B8(a, b);
    float maxDy = fn_802AB6B8(a, b);
    float nearD2 = fn_802AB6B8(a, b);
    Actor* self = a->self;

    if ((en1 & en2) && !(lbl_803D527C[0] < next)) {
        next = lbl_803D527C[0] + delay;
        S32* list = 0;
        int count;
        int nearest = 0;
        S32 id = fn_800875B8(name);
        if (id != -1) {
            tgt = fn_8002F040(&id, 1, self, excl, 1);
        } else if (fn_80190C20(name, "avatar") == 0) {
            nearest = 1;
        } else if (fn_80190D44(name, "beetargets") == 0) {
            list = lbl_803909A8;
            count = 0x14;
        } else if (fn_80190D44(name, "acornstorm") == 0) {
            list = lbl_803909F8;
            count = 10;
            nearest = 1;
        } else if (fn_80190D44(name, "stinktarget") == 0) {
            list = lbl_80390A20;
            count = 7;
            nearest = 1;
        } else if (fn_80190D44(name, "boartarget") == 0) {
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
                fn_801CA6EC(lbl_803D5340, 0x10000, &q, self, 0);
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
    fn_802AB564(a, b, (int)tgt);
    fn_802AB5A4(a, b, next);
    fn_802AB564(a, b, ok);
}
