#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { S32 value; S32 mask; };
struct Anim { char pad0[2]; U16 locked; char pad4[0x104 - 4]; U32 event; char track[4]; };   // model block at +0x80
struct Body { char p0[0x10c]; S32 f10c; };
struct Actor { VS5(a) virtual Body* Obj(); };   // targetable part of an object, at +0x190
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature;
struct Rot33 : Mtx33 {
    Rot33& operator=(const Rot33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Object {                            // sender of a message
    S32 type; char p4[0x30]; Vec3f pos; char p40[0x24]; Vec3f vel;
    char p70[0x1fc - 0x70]; S32 kind;
    const Vec3f& Pos() const { return pos; }
};
struct Creature {
    char p0[0x28]; GP(Body) f28;
    char p2c[8]; Vec3f pos;                // +0x34
    Rot33 rot; Vec3f vel;                  // +0x40, +0x64
    char p70[0x10]; GP(Anim) model;        // +0x80
    char p84[0x15c - 0x84]; GP(Vec3f) center;
    char p160[0x24c - 0x160]; S32 f24c, f250;
    char p254[0x374 - 0x254]; GP(Actor) f374; GP(Body) f378;
    char p37c[0x7c0 - 0x37c]; S32 max7c0, cur7c4;
    char p7c8[0x824 - 0x7c8]; S32 stance;  // +0x824
    char p828[8]; F32 health;              // +0x830
    char p834[0x85c - 0x834]; S32 f85c;
    char p860[8]; S32 f868;
    char p86c[0xc]; S32 f878;
    char p87c[0x894 - 0x87c]; S32 helpers; S32 carry; GP(Creature) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect; GP(void) effect2;
    char p8e4[4]; S32 sound1, sound2;
    GP(Creature) grabber;                  // +0x8f0
    char p8f4[0x904 - 0x8f4]; S32 f904; GP(char) target;
    char p90c[0x928 - 0x90c]; S32 state;   // +0x928
    char p92c[0x944 - 0x92c]; S32 event;
    char p948[0xc]; Vec3f effectPos; S32 running;   // +0x954, +0x960
    char p964[0x984 - 0x964]; F32 goalYaw;
    char p988[8]; GP(char) trail[5];       // +0x990
    char p9a4[0xa20 - 0x9a4]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pa78[4]; GP(char) group; char pa80[4]; Vec3f home;   // +0xa7c, +0xa84
    char pa90[0xac4 - 0xa90]; S32 fac4, fac8;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void SetVel(const Vec3f& a) { vel = a; }
    int State() { return state; }
    int Stance() { return stance; }
    int Carry() { return carry; }
    void SetTarget(Actor* a);
    void RemoveHelper(int j)
    {
        for (; j < helpers; j++) {
            if (j == helpers - 1) helper[j] = 0;
            else helper[j] = helper[j + 1];
        }
        helpers--;
    }
};
// Character body (vptr at +0x30): entries 11, 17, 20, 67.
struct Ch {
    char pad[0x30];
    VS8(a) VS3(b) virtual void V60(int);
    VS5(c) virtual void V90();
    VS2(d) virtual void Va8();
    VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS6(j) virtual void V220();
};
struct Blast { Vec3f pos; char padc[0xc]; F32 range; char p1c[4]; GP(Creature) found; };   // area messages
struct Gather { Vec3f pos; F32 radius; GP(Creature) owner; GP(Creature) slot[5]; };
struct Level { S32 f0; S32 id; };
struct World { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(World) gWorld;
extern TypeId kClass_Avatar[], kClass_Catapult[];
extern F32 lbl_803D5278[];                              // frame time
extern Vec3f lbl_803D6148, lbl_803D613C;                // forward, zero
extern S32 lbl_80405708;
extern S32 lbl_80405F88;                                // RNG
int fn_8002F420(void*, Creature*);
void fn_8007E458(void*, Creature*);
void fn_800939F8(Creature*, int);
void CEnemy_TurnToward(Creature*, const Vec3f&);                    // move to
void fn_800B59C8(Creature*, Vec3f*);
void fn_800B5F04(Creature*);
void fn_800B5F44(Creature*);
void fn_800B5FAC(Creature*);
void fn_800B64D0(Creature*);
void CEnemy_SetState(Creature*, int);                       // set state
void fn_800B6A34(Creature*, int);
int fn_800B7A94(Creature*, void*);
int fn_800B7C04(Creature*, void*);
void fn_800D0D1C(Creature*);
int fn_800D0D74(Creature*, int);
void fn_800D7200(Creature*);
int fn_800D8010(void*, int);
void fn_800DA1F0(void*, Creature*);
int fn_800DA568(void*, int, int);
int fn_801C0BA4(const char*, Creature*, S32*);
int Sfx_Play3DAtPos(const char*, const Vec3f*, int);
void SfxLoop_Stop(S32*);
float RandRange(S32* seed, float lo, float hi);
void CMover_MoveForward(Creature*, float);
void fn_802062BC(Creature*, float, float, float);
void CSimple_UpdateCollisionMask(Creature*);
void fn_8020B464(Creature*, int, void*, Object*);
void fn_8020B538(Creature*, float, float);
void fn_8020B644(Creature*);
void CActor_MarkForDeath(Creature*, float);
void fn_8023B864(Creature*, int, int);
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
int CActor_GetBoneMatrixAlt(Creature*, const char*);                // node index by name
Vec3f CActor_GetBonePos(Creature*, int);                      // node position
void fn_802523D0(Creature*);
void fn_80252418(Creature*);
void fn_8026F95C(Anim*, int, int);
int fn_80287308(void*);
int ParticleEffect_Spawn(const char* name, Vec3f* pos, Vec3f* dir, F32* scale, int, float, float, int, float, float, int, int, int, int);
void* ParticleEmitter_Create(const char* name, Vec3f* pos, int, Vec3f* vel, int, int, int, int, int);
int ParticleEmitter_Kill(void*);
void ts_SetVarInt(Anim*, int, const char*, void*);
void fn_802B01AC(char*, float);
}
static inline bool IsType(Object* o, TypeId* t) { return (o->type & t->mask) == t->value; }
inline void Creature::SetTarget(Actor* a)
{
    f374 = a;
    if (f374 != 0) {
        f28 = f374->Obj();
        f378 = f374->Obj();
        if (lbl_80405708 != 0) f378->f10c |= lbl_80405708;
    } else {
        f28 = 0;
        f378 = 0;
    }
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
// Message handler of an animal-form creature. p: the creature, msg: message id (low 16 bits), d: message data, o: sender.
// State() / Stance() / Carry() stand in the second test of a pair so that g++ does not fold the equalities into a range check.
extern "C" void fn_800B3318(Creature* p, U32 msg, void* d, Object* o)
{
    Vec3f v, w;
    F32 f;
    int i;
    switch (msg & 0xffff) {
    case 0x101:
        if (p->f878 != 0 && p->carry != 0 && p->stance == 9 && *(S32*)d == 0xc) fn_800B6A34(p, 0);
        break;
    case 0x37:
        switch (p->stance) {
        case 1: case 7: case 8:
            if (o && IsType(o, kClass_Avatar)) p->event = 1;
            break;
        case 4:
            fn_801C0BA4("angler_hit_tak", p, 0);
            break;
        case 9:
            if (p->state == 3) fn_801C0BA4("spider_hit_tak", p, 0);
            break;
        case 10:
            if (p->state == 3) fn_801C0BA4("spiderAngler_hit_tak", p, 0);
            break;
        case 3:
            fn_801C0BA4("stalker_hit_tak", p, 0);
            break;
        }
        break;
    case 0x27: {
        Vec3f ov, dir;
        if (p->state == 0x14) break;
        if (gWorld->level->id == 7) break;
        if (!o || !IsType(o, kClass_Catapult)) break;
        p->fac4 = 1;
        p->f250 = 1;
        p->f24c = 1;
        CSimple_UpdateCollisionMask(p);
        CEnemy_TurnToward(p, Vec3f(o->pos));
        ov = o->vel;
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.0f;
        p->speed = -10.0f;
        p->moveOn = 0;
        p->aimOn = 1;
        p->turnOn = 1;
        dir = p->Pos() - o->Pos();
        dir.Normalize();
        dir *= ov.Length() * 1.5f;
        SetY(dir, 10.0f);
        p->pos = p->pos + dir * lbl_803D5278[0];
        p->SetVel(dir);
        p->health -= 0.5f;
        if (!(p->health <= 0.0f)) CEnemy_SetState(p, 0x14);
        else CEnemy_SetState(p, 5);
        break;
    }
    case 0xc:
        if (p->f85c != 0) {
            p->f85c = 0;
            ((Ch*)(void*)p)->V60(0);
            fn_802523D0(p);
            fn_800D0D74(p, 0);
            fn_8020B538(p, 0.5f, 0.8f);
        }
        if (p->f868 != 0 && p->stance == 1) CEnemy_SetState(p, 0x15);
        break;
    case 0x15:
        if (*(S32*)d == 4 && o->kind == 0xba) *(S32*)d = 1;
        fn_800B7C04(p, d);
        break;
    case 0x21:
        if (p->stance == 6 || p->stance == 0xb) break;
        if (p->group) {
            int n = fn_800D8010(p->group, 2);
            int left = n - fn_800DA568(p->group, 5, 2);
            if (left > 0) {
                p->pos = p->home;
                CEnemy_SetState(p, 5);
                break;
            }
        }
        CActor_MarkForDeath(p, 5.0f);
        CEnemy_SetState(p, 5);
        break;
    case 0x23:
        for (i = 0; i < p->helpers; i++) {
            if (p->helper[i] == (Creature*)o) p->RemoveHelper(i);
        }
        break;
    case 0x12f:
        if (p->state == 6 || p->State() == 5) break;
        if (p->model->locked & 1) break;
        if (p->stance == 0 && (p->state == 0x10 || p->State() == 0x11)) break;
        w = p->Pos() - ((Blast*)d)->pos;
        f = LenSq(w);
        p->hit.dir = ((Blast*)d)->pos;
        w.Normalize();
        p->hit.from = w;
        if (!(f >= ((Blast*)d)->range + 0.5f)) {
            if (p->stance == 0xb) {
                if (!(f >= 1.0f)) ((Ch*)(void*)p)->V220();
            } else ((Ch*)(void*)p)->V220();
        }
        break;
    case 0x12e:
        if (p->state == 5) break;
        if (p->model->locked & 1) break;
        if (p->carry == 4 || p->Carry() == 3) break;
        if (p->state == 6) break;
        if (p->stance == 0 && (p->state == 0x11 || p->State() == 0x10)) break;
        if (p->cur7c4 >= p->max7c0) break;
        fn_8007E458(d, p);
        break;
    case 0xe2:
        switch (p->state) {
        case 5: case 6: case 0xe: case 0x18: case 0x19: case 0x1d: case 0x1e:
            break;
        default:
            if (p->carry == 0) fn_8007E458(d, p);
            break;
        }
        break;
    case 0xd1:
        switch (p->state) {
        case 5: case 6: case 0x1d:
            break;
        default:
            if (p->carry != 0) break;
            if (((Gather*)d)->owner == p) break;
            w = p->Pos() - ((Gather*)d)->pos;
            f = w.x * w.x + w.z * w.z;
            if (!(f >= ((Gather*)d)->radius * ((Gather*)d)->radius)) {
                for (int i = 0; i <= 4; i++) {
                    if (((Gather*)d)->slot[i] == 0) {
                        ((Gather*)d)->slot[i] = p;
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 0x71:
        if (p->stance == 0xb && p->state == 0x15) p->running = 0;
        break;
    case 0xc6:
        if (p->state == 5 || p->State() == 6 || p->state == 0 || p->State() == 4) break;
        fn_800B7A94(p, d);
        break;
    case 0xdc:
        if (p->state == 5) break;
        if ((p->model->locked & 1) && p->stance == 2) break;
        if (fn_8002F420(d, p)) ((Blast*)d)->found = p;
        break;
    case 0x59:                             // animation events
        switch (p->model->event & 0xffffff) {
        case 2:
            p->moveOn = 1;
            break;
        case 4:
            if (p->fac4 == 0) {
                v.Set(0.0f, 0.0f, 0.0f);
                CMover_MoveForward(p, 0.0f);
                p->vel = v;
            }
            p->moveOn = 0;
            break;
        case 8:
            p->aimOn = 1;
            break;
        case 0x10:
            fn_802062BC(p, 0.0f, 0.0f, 0.0f);
            p->aimOn = 0;
            break;
        case 0x20:
            fn_800B5F44(p);
            break;
        case 0x40:
            fn_800B5FAC(p);
            break;
        case 0x100:
            p->running = 0;
            break;
        case 0x200: {
            int id = CActor_GetBoneMatrixAlt(p, "head");
            Vec3f at;
            Zero(at);
            SetY(at, 0.6f);
            SetZ(at, 0.2f);
            at = at * p->Rot();
            at += CActor_GetBonePos(p, id);
            Sfx_Play3DAtPos("spider_reload", &at, 0);
            Vec3f vel;
            Zero(vel);
            SetY(vel, 3.0f);
            p->effect = ParticleEmitter_Create("SpiderShot", &at, 0, &vel, 0, 0, 1, 0, -1);
            ParticleEffect_Spawn("BarrelExp", &at, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            break;
        }
        case 0x400:
            if (p->effect) {
                ParticleEmitter_Kill(p->effect);
                p->effect = 0;
            }
            break;
        }
        break;
    case 0xd9: {
        Vec3f dir = o->Pos() - *p->center;
        if (!Normalize(dir)) dir = lbl_803D6148;
        p->health -= *(F32*)d;
        Zero(p->effectPos);
        CEnemy_SetState(p, 4);
        break;
    }
    case 0xc8:
        p->SetTarget(o ? (Actor*)((char*)o + 0x190) : 0);
        Sfx_Play3DAtPos("bamboo_gate_smash", &p->pos, 0);
        ParticleEffect_Spawn("BarrelExp", p->center, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        p->hit.m0 = 0;
        if (p->stance == 2) CEnemy_SetState(p, 0x11);
        else CEnemy_SetState(p, 5);
        break;
    case 0x13e:
        if (p->grabber) break;
        switch (p->state) {
        case 0: case 5: case 6: case 0xe: case 0x12: case 0x13: case 0x16: case 0x18: case 0x19: case 0x1c:
            return;
        case 0x10: case 0x11:
            switch (p->stance) {
            case 0: case 4: case 6:
                return;
            }
            break;
        }
        fn_8007E458(d, p);
        break;
    case 0x140:                            // grabbed by the eagle: drop everything
        fn_8023B864(p, -1, 0);
        fn_8026F95C(p->model, 1, -1);
        Zero(v);
        p->vel = v;
        p->moveOn = 0;
        p->aimOn = 0;
        p->turnOn = 0;
        if (p->f878) fn_800B6A34(p, 0);
        if (p->effect) ParticleEmitter_Kill(p->effect);
        if (p->effect2) ParticleEmitter_Kill(p->effect2);
        p->effect = 0;
        p->effect2 = 0;
        fn_800B5F04(p);
        if (p->group) {
            fn_800DA1F0(p->group, p);
            fn_800B64D0(p);
        }
        if (p->sound1) SfxLoop_Stop(&p->sound1);
        fn_80252418(p);
        fn_8020B644(p);
        CEnemy_SetState(p, 0x1d);
        switch (p->stance) {
        case 1:
            if (p->helpers > 0) {
                for (i = 0; i < 5; i++) {
                    if (p->trail[i]) {
                        fn_80287308(p->trail[i]);
                        p->trail[i] = 0;
                    }
                }
                do {
                    p->helpers--;
                    Creature* m = p->helper[p->helpers];
                    CActor_StartAnimation(m, 0x1600, 1, 0, 0);
                    fn_802B01AC(m->model->track, 1.0f);
                    m->rot = p->rot;
                    Vec3f t;
                    Zero(t);
                    SetY(t, 3.0f);
                    SetZ(t, -3.0f);
                    t.x = RandRange(&lbl_80405F88, -3.0f, 3.0f);
                    t = t * m->Rot();
                    m->SetVel(t);
                } while (p->helpers > 0);
            }
            break;
        case 0:
            fn_800D0D1C(p);
            break;
        case 2:
            fn_800D0D1C(p);
            break;
        case 6:
            if (p->f904) {
                *(F32*)(p->target + 0x6534) = 1.0f;
                *(F32*)(p->target + 0x6538) = 1.0f;
                *(S32*)(p->target + 0x6364) = 0;
                p->f904 = 0;
                if (p->trail[0]) fn_80287308(p->trail[0]);
            }
            break;
        case 3: case 4: case 5: case 7: case 8: case 9: case 10: case 11:
            break;
        }
        fn_800B59C8(p, &w);
        v = p->grabber->vel;
        v.Normalize();
        f = 7.0f;
        ParticleEffect_Spawn("saEagleGrab", &w, &v, &f, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        p->effect = ParticleEmitter_Create("saEagleGrabTrail", &p->pos, 0, 0, 0, 0, 0, 0, -1);
        ts_SetVarInt(p->grabber->model, 3, "hEmitterTarget", p->effect);
        p->effect = 0;
        break;
    case 0x13d:
        p->grabber = (Creature*)o;
        break;
    case 0x141:
        p->grabber = 0;
        break;
    case 0x39:
        if (p->stance == 7 || p->Stance() == 8 || p->stance == 6) {
            if (gWorld->level->id == 0x13) {
                p->moveOn = 0;
                p->vel = lbl_803D613C;
                p->pos = p->home;
                CEnemy_SetState(p, 1);
                ((Ch*)(void*)p)->Va8();
                ((Ch*)(void*)p)->V90();
                if (p->f24c) p->f24c = 0;
            }
            if (p->stance == 6 && (p->f904 || p->fac8)) {
                fn_800939F8(p, 0);
                CEnemy_SetState(p, 5);
            }
        }
        if (p->stance == 7) fn_800D7200(p);
        break;
    default:
        fn_8020B464(p, msg, d, o);
        break;
    }
}
