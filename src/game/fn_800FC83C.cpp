#include "port/types.h"
#include "math/vec.h"

struct TypeId { S32 val; S32 mask; };
struct Item {
    S32 type;                       // +0x00
    U8 pad4[0x1fc - 4];
    S32 kind;                       // +0x1fc
    bool IsA(const TypeId& t) const { return (type & t.mask) == t.val; }
};
struct Holder { U8 pad0[0x2828]; GP(Item) item; };
struct Player {
    U8 pad0[0x64];
    Vec3f vel;                      // +0x64
    U8 pad70[0x32c - 0x70];
    S32 hand;                       // +0x32c
    U8 pad330[0x40c - 0x330];
    GP(Holder) held[8];             // +0x40c
    Holder* Held() { return held[hand]; }
};
struct Hero { U8 pad0[0x5bdc]; S32 fast; };
struct Level { S32 f0; S32 id; };
struct World {
    U8 pad0[0x3a0];
    GP(Level) level;                // +0x3a0
    U8 pad3a4[0x3dc - 0x3a4];
    GP(Hero) players[2];            // +0x3dc
    U32 count;                      // +0x3e4
    Hero* Get(U32 i) { return i < count ? players[i] : 0; }
};
struct Camera {
    U8 pad0[0x10];
    GP(Player) player;              // +0x10
    U32 flags;                      // +0x14
    U8 pad18[0x30 - 0x18];
    Vec3f eye;                      // +0x30
    U8 pad3c[0xb4 - 0x3c];
    U32 mode;                       // +0xb4
    U8 padb8[0xcc - 0xb8];
    F32 gap;                        // +0xcc
    U8 padd0[0xe8 - 0xd0];
    F32 speed;                      // +0xe8
    F32 accel;                      // +0xec
    F32 cur;                        // +0xf0
    F32 limit;                      // +0xf4
    U8 padf8[0x100 - 0xf8];
    F32 reach;                      // +0x100
    U8 pad104[0x13c - 0x104];
    S32 slow;                       // +0x13c
    S32 holding;                    // +0x140
};

extern "C" {
extern TypeId kClass_Simple[];
extern GP(World) gWorld;
void fn_800F65B0(Camera*, int, Holder*, S32*);
void fn_800FED0C(Camera*, int);
void fn_800FED44(Camera*, float);
}

// Camera follow speed update: moves the camera towards `out` along the current direction with the speed state
// cur (acceleration accel, limit limit); `out` is replaced by the stepped position.
extern "C" void fn_800FC83C(Camera* c, Vec3f* out, float dt, float scale)
{
    Holder* held = c->player->Held();
    int hand = c->player->hand;
    c->holding = 0;
    fn_800F65B0(c, hand, held, &c->holding);
    Vec3f d, n, vel;
    d = *out - c->eye;
    n = d;
    n.Normalize();
    vel = c->player->vel;
    float speed = c->speed;
    float dist = d.Length();
    int busy = 0;
    if (c->slow && hand == 11) {
        Item* it = c->player->Held()->item;
        if (it && it->IsA(kClass_Simple[0])) busy = it->kind == 10;
    }
    if (dist < fabsf(c->reach) && speed < 0.5f && !(c->flags & 0xa0200) && !(hand == 4 && c->holding == 0)
        && hand != 6 && hand != 2 && hand != 5 && c->slow && !busy) {
        fn_800FED0C(c, 1);
    } else if (!(c->mode & 4) || (c->flags & 0x200)) {
        if (c->cur < c->limit) c->cur += dt * c->accel;
        if (!(hand == 4 && c->holding == 0)) {
            if (speed < 29.0f && c->cur >= 29.0f) c->cur = 29.0f;
            if (c->cur > c->limit) c->cur = c->limit;
        } else if (c->flags & 0x180040) {
            fn_800FED0C(c, 1);
            fn_800FED44(c, 6.0f);
        } else {
            fn_800FED44(c, 35.0f);
        }
    }
    if (speed < c->limit && fabsf(c->gap) < fabsf(c->reach) && n.y < 0.8f)
        speed = c->cur;
    else
        speed = c->cur * 2.0f;
    if (gWorld->level->id == 0x28 && gWorld->Get(0)->fast) speed *= 10.0f;
    speed *= scale * dt;
    if (dist > (n * speed).Length()) *out = c->eye + n * speed;
}
