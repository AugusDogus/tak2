#include "port/types.h"
#include "math/vec.h"
struct Model {
    char p0[1];
    U8 flags;                            // +0x01
    char p2[0x102];
    U32 state;                           // +0x104
};
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    char p40[0x24];
    Vec3f vel, accel;                    // +0x64, +0x70
    char p7c[4];
    GP(Model) model;                     // +0x80
    char p84[0x88];
    U32 flags;                           // +0x10c
    char p110[0x84];
    char id[0x1d8];                      // +0x194
    F32 yaw;                             // +0x36c
    const Vec3f& Pos() const { return pos; }
};
struct Control {
    char p0[0x128];
    char feet[0x74];                     // +0x128
    char rotA[0x3cc];                    // +0x19c
    char rotB[0x227c];                   // +0x568
    S32 mode;                            // +0x27e4
    F32 scale, yaw, rate;
    S32 turnMode;                        // +0x27f4
};
struct Carry {
    GP(Actor) owner;
    char p4[4];
    char path[0xe8];                     // +0x08
    GP(Control) ctl;                     // +0xf0
    char pf4[0x2c];
    GP(Actor) object;                    // +0x120
    S32 f124, f128;
    U8 bone;                             // +0x12c
    char p12d[3];
    S32 f130;
    char p134[0x398];
    F32 f4cc, f4d0;
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern char lbl_803D5340[];              // message hub
Actor* fn_8015C2BC(Actor*);              // object to pick up
void fn_80130734(Control*);
void fn_80252418(Actor*);
void fn_8010F194(Actor*, void*);
float fn_8018C24C(float, float);         // atan2
void fn_801187FC(Actor*, int, int, int, int, int);   // start player animation
int fn_8023B8C8(Actor*, int, int, int, int);         // play animation
int fn_802ABAD4(Model*, int, const char*);           // model int property
int fn_8023B958(Actor*, const char*, U8*);           // out a3=1
void fn_801CA6EC(void*, int, void*, void*, void*);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Carry power: enter (per-frame part: fn_8015B434). Picks the object (or ends the power when there is none), takes
// it over, turns the player to face it and stands 0.6 in front of it, starts the lift animations (player 0x6500,
// object 0x300), reads the object's two carry properties and announces the pick-up.
extern "C" void fn_8015AF5C(Carry* s)
{
    s->object = fn_8015C2BC(s->owner);
    if (!s->object) {
        fn_80130734(s->ctl);
        return;
    }
    fn_80252418(s->object);
    s->object->model->flags |= 0x80;
    s->object->model->state &= ~1u;
    s->object->flags |= 0x10000;
    fn_8010F194(s->owner, s->path);
    s->ctl->turnMode = 5;
    s->ctl->mode = 4;
    Vec3f d = s->object->Pos() - s->owner->Pos();
    s->owner->yaw = Yaw(d);
    SetY(d, 0.0f);
    d.Normalize();
    d *= 0.6f;
    s->owner->pos = s->object->pos - d;
    Zero(s->owner->vel);
    Zero(s->owner->accel);
    fn_801187FC(s->owner, 0x6500, 0, 0, 0, 1);
    fn_8023B8C8(s->object, 0x300, 0, 0, 0);
    s->f124 = fn_802ABAD4(s->object->model, 3, "bBoomdustTrail") ? 1 : 0;
    fn_8023B958(s->object, "main", &s->bone);
    s->f4cc = 2.0f;
    s->f4d0 = 1.5f;
    s->f128 = fn_802ABAD4(s->object->model, 3, "bCheckForBoomdustPiles") ? 1 : 0;
    s->f130 = 0;
    fn_801CA6EC(lbl_803D5340, 0x200de, 0, s->owner, s->object ? s->object->id : 0);
    fn_801CA6EC(lbl_803D5340, 0x800fb, 0, 0, 0);
    fn_80140B64(s->ctl->feet, s->ctl->rotA);
    fn_80140BC0(s->ctl->feet, s->ctl->rotB);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0,fn_802ABAD4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0,fn_802ABAD4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000,fn_802ABAD4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000 PPC_POKE=a1+0=0x92610000,0x92600034=0x3f800000,0x92610034=0x3f800000,0x9260003c=0x40000000,0x9261003c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000 PPC_POKE=a1+0=0x92610000,0x92600034=0x40400000,0x92610034=0x3f800000,0x9260003c=0x40000000,0x9261003c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000 PPC_POKE=a1+0=0x92610000,0x92600034=0xc0400000,0x92610034=0x3f800000,0x9260003c=0x40000000,0x9261003c=0x40000000
