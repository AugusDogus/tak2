// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x9210032c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x9210032c=4 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0;fn_800F65B0:a4+0=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x9210032c=6 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0x200
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x92100064=0,0x92100068=0,0x9210006c=0,0x9210032c=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x92100064=0,0x92100068=0,0x9210006c=0,0x9210032c=4 PPC_AFTER=fn_800F65B0:a4+0=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0x200
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff_c: frange=3 zeroish=fn_800F65B0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"

struct Save {
    U8 pad0[0x104];
    U32 flags;                      // +0x104
};
struct Actor {
    U8 pad0[0x30];
    VS8(a) VS2(b)
    virtual Vec3f* Centre();        // vtable at +0x30
};
struct Player : Actor {
    U8 pad34[0x64 - 0x34];
    Vec3f vel;                      // +0x64
    U8 pad70[0x80 - 0x70];
    GP(Save) save;                  // +0x80
    U8 pad84[0x1d0 - 0x84];
    Vec3f head;                     // +0x1d0
    U8 pad1dc[0x32c - 0x1dc];
    S32 hand;                       // +0x32c
    U8 pad330[0x40c - 0x330];
    GP(char) held[8];               // +0x40c
    char* Item() { return held[hand]; }
};
struct Camera {
    U8 pad0[0x10];
    GP(Player) player;              // +0x10
    U8 pad14[0x24 - 0x14];
    Vec3f angles;                   // +0x24
    Vec3f eye;                      // +0x30
    Vec3f focus;                    // +0x3c
    Vec3f lastFocus;                // +0x48
    U8 pad54[0x70 - 0x54];
    Vec3f centre;                   // +0x70
    Vec3f grip;                     // +0x7c
    U8 pad88[0xec - 0x88];
    F32 nearLimit;                  // +0xec
    F32 pad_f0;
    F32 farLimit;                   // +0xf4
    U8 padf8[0x140 - 0xf8];
    S32 holding;                    // +0x140
    U8 pad144[0x14c - 0x144];
    F32 height;                     // +0x14c
    U8 pad150[0x174 - 0x150];
    F32 yaw;                        // +0x174  radians
};

extern "C" {
extern F32 lbl_80406F88;      // degrees -> radians
extern GP(char) lbl_8040572C;       // camera table
extern char lbl_803C60B0[];         // breadcrumb table
Vec3f fn_8010C2E0(Player*);
void fn_800FC7D0(Vec3f*);
void fn_800F65B0(Camera*, int, char*, S32*);
int fn_800F647C(Vec3f*, float, float, F32*);
void fn_802152D8(char*);
void* memset(void*, int, unsigned);
}

static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }

// Update the follow camera of a player: choose the focus, track the player with a leash and write the new look-at
// position to out; commit != 0 also stores the pose.
extern "C" void fn_800FA600(Camera* c, Vec3f* out, float dt, int commit)
{
    Save* save = c->player->save;
    Vec3f grip, centre, d;
    Vec3f lift(0.0f, 0.4205f, 0.0f);
    Vec3f vel, goal, step;
    grip = fn_8010C2E0(c->player);
    centre = *c->player->Centre();
    vel = c->player->vel;
    fn_800FC7D0(&vel);
    char* item = c->player->Item();
    int hand = c->player->hand;
    c->holding = 0;
    fn_800F65B0(c, hand, item, &c->holding);
    if (vel.x == 0.0f && vel.y == 0.0f && vel.z == 0.0f && !(save->flags & 0x200)
        && !(hand == 4 && c->holding == 0) && hand != 6 && hand != 2 && hand != 5 && !commit) {
        grip = c->grip;
        centre = c->centre;
    } else {
        c->grip = grip;
        c->centre = centre;
    }
    d = grip - centre;
    if ((save->flags & 0x200) && !commit) {
        goal = c->player->head + lift;
        goal.y += c->height;
        step = goal - c->focus;
        if (!(step.y <= dt * 2.0f)) out->y = Y(c->focus) + dt * 2.0f;
        else out->y = Y(c->focus) + step.y;
        if (!(fabsf(step.x) <= dt * 2.0f)) {
            if (!(step.x >= 0.0f)) out->x = c->focus.x - dt * 2.0f;
            else out->x = c->focus.x + dt * 2.0f;
        } else
            out->x = c->focus.x + step.x;
        if (!(fabsf(step.z) <= dt * 2.0f)) {
            if (!(step.z >= 0.0f)) out->z = Z(c->focus) - dt * 2.0f;
            else out->z = Z(c->focus) + dt * 2.0f;
        } else
            out->z = Z(c->focus) + step.z;
    } else {
        *out = centre;
        out->y += c->height;
    }
    if (commit) {
        c->focus = *c->player->Centre();
        SetY(c->focus, Y(c->focus) + c->height);
        F32 yaw = Y(c->angles);
        fn_800F647C(&c->eye, out->x, out->z, &yaw);
        SetY(c->angles, yaw);
        c->yaw = Y(c->angles) * lbl_80406F88;
        c->lastFocus = c->focus;
        fn_802152D8(lbl_8040572C);
        c->grip = *c->player->Centre();
        c->centre = c->grip;
        memset(lbl_803C60B0, 0, 0x320);
        c->nearLimit = 16.0f;
        c->farLimit = 20.0f;
    }
}
