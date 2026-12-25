// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff: vfill=3 vstk=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff_c: vsret=3 vargs=3 frange=8 zeroish=fn_80119BE8
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { char pad[0x1c]; F32 dt; char pad20[8]; F32 f28; };
struct Path;
struct Anim;
struct Pads;
struct Actor;
extern "C" {
extern Clock lbl_803D525C;               // game clock
void fn_80136478(void*);
void fn_801550F8(char*, float);
void fn_80161B04(void*);
float fn_8026BB1C(Path*);                // path length
int fn_802ABEEC(Anim*, int);             // current animation id
int fn_80119BE8(Pads*, int);
void fn_801150F4(Actor*, const char*, int, int);
void fn_8023BDC4(Actor*, int, float);    // set animation speed
void fn_8010F108(Actor*, int);
void fn_8010F7AC(Actor*, int);
void fn_801187FC(Actor*, int, int, int, int, int);   // start a move
void fn_8020D3A0(Mtx33*, Vec3f*, int, int, int);
void fn_80294BF0(void*);                 // release effect
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Path being followed (vptr at +0x14): slot 1 gives the position for time t, slot 2 the direction, slot 9 sets the step.
struct Path {
    char pad[0x14];
    VS1(a) virtual Vec3f At(float t);
    virtual Vec3f Dir(float t);
    VS6(b) virtual void SetStep(float step);
    Vec3f End() { return At(fn_8026BB1C(this)); }
};
struct ActorBase {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c) virtual void Moved();
    VS8(d) VS8(e) VS7(f) virtual Vec3f* Speed();
};
struct Actor : ActorBase {
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    char pad70[0x10];
    GP(Anim) anim;
    char pad84[0x330 - 0x84];
    GP(Pads) pads;
};
struct Tables { char pad[0x4d8]; F32 speed; F32 f4dc, k0, k1; };
struct Body {
    char pad[0x128];
    Tables tables;
    char pad610[0x618 - 0x128 - sizeof(Tables)];
    F32 f618;
    char pad61c[0x2824 - 0x61c];
    S32 flapping;
    char pad2828[0x1c];
    Vec3f pos;
    char pad2850[0x70];
    S32 start;
};
struct Hooks { char pad[0x30]; GP(char) h30; char pad34[0xb4]; };
struct Squirrel {
    GP(Actor) actor;
    GP(char) vt;
    Hooks hooks;
    GP(Body) body;
    char padf4[0x1c];
    char box[0x70];
    char state[0x5c];
    F32 speed, meter, shown;
    char pad1e8[8];
    F32 f1f0, f1f4;
    S32 slow;
    S32 armed;
    char pad200[4];
    GP(void) effect;
    char pad208[4];
    GP(Path) path;
    F32 t;
    S32 onPath;
};

// Per-frame update of the squirrel state p (path +0x20c, time +0x210, body +0xf0): follows the path, or updates the
// flap meter.
extern "C" void fn_80161274(Squirrel* p) {
    float dt = lbl_803D525C.dt;
    fn_80136478(p->body);
    fn_801550F8(p->box, 1.0f);
    fn_80161B04(p);
    if (p->onPath) {
        p->path->SetStep(0.25f);
        p->t += dt * 3.0f;
        if (!(p->t <= fn_8026BB1C(p->path))) {
            p->onPath = 0;
            p->body->flapping = 0;
            Vec3f v = p->path->End();
            Zero(p->actor->vel);
            p->actor->pos = v;
            p->body->pos = v;
            p->actor->Moved();
            fn_8010F108(p->actor, 1);
            fn_801187FC(p->actor, 0x100, 0, 0, 0, 1);
        } else {
            p->body->flapping = 0;
            Vec3f v = p->path->At(p->t);
            {
                Vec3f d = v - p->actor->pos;
                p->actor->vel = d;
            }
            p->actor->pos = v;
            p->body->pos = v;
            Vec3f d = p->path->Dir(p->t);
            fn_8020D3A0(&p->actor->rot, &d, 2, 1, 1);
            p->actor->Moved();
        }
    } else if ((S16)fn_802ABEEC(p->actor->anim, 0) != 0x1b00) {
        if (p->body->flapping == 0) {
            if (p->armed) {
                p->f1f0 = p->body->f618;
                p->armed = 0;
            } else {
                float k = lbl_803D525C.f28;
                p->f1f0 = 0.0f;
                if (!(p->actor->Speed()->y >= 0.0f)) {
                    if (fn_80119BE8(p->actor->pads, 4)) {
                        fn_801150F4(p->actor, "squirrelFlap", 1, 0);
                    } else {
                        fn_801150F4(p->actor, "squirrelFlap", 0, 0);
                        p->slow = 0;
                    }
                }
                if (p->slow == 0) {
                    Tables* h = &p->body->tables;
                    p->speed = (h->k0 * p->speed + k * h->speed) / (h->k0 + k);
                    p->meter = (p->meter * h->k1 + p->speed * k) / (h->k1 + k);
                    if (!(p->meter >= 0.0f)) p->meter = 0.0f;
                    if (!(p->meter >= 1.0f)) p->shown = p->meter;
                    else p->shown = 1.0f;
                } else {
                    fn_8023BDC4(p->actor, 0, -p->f1f4 * 0.5f + 0.5f);
                }
            }
        } else if (p->body->start) {
            p->armed = 1;
            {
                Hooks* h = &p->hooks;
                h->h30 = p->state;
            }
            p->speed = p->body->tables.speed;
            p->meter = 0.0f;
            p->shown = 0.0f;
            fn_801150F4(p->actor, "squirrelFlap", 0, 0);
            p->f1f0 = 0.0f;
            fn_8010F7AC(p->actor, 0);
            if (p->slow) p->slow = 0;
        }
    }
    if (p->body->flapping) fn_8010F7AC(p->actor, 0);
    if (!(p->speed >= p->body->tables.f4dc * 0.7f)) {
        if (p->effect) {
            fn_80294BF0(p->effect);
            p->effect = 0;
        }
    }
}
