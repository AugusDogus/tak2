#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80406F88;       // degrees to radians
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; };
struct Pad;
struct Player {
    char pad0[0x80];
    GP(Model) model;                     // +0x80
    char pad84[0x210 - 0x84];
    S32 mode;                            // +0x210
    char pad214[0x330 - 0x214];
    GP(Pad) pad;                         // +0x330
};
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded, m958, wasGrounded, m960, m964, m968, skip;   // +0x954
    char pad970[0x99c - 0x970];
    F32 lean;                            // +0x99c
    char pad9a0[0x9d8 - 0x9a0];
    F32 turn, slope;                     // +0x9d8
    char pad9e0[0x9f4 - 0x9e0];
    F32 fall;                            // +0x9f4
    char pad9f8[0xa08 - 0x9f8];
    S32 flipped;                         // +0xa08
    F32 hopTime;                         // +0xa0c
    char pada10[0xa60 - 0xa10];
    S32 trick;                           // +0xa60
    char pada64[0xaa4 - 0xa64];
    S32 maa4;                            // +0xaa4
    char padaa8[0xbec - 0xaa8];
    F32 rise;                            // +0xbec
    char padbf0[0xca0 - 0xbf0];
    F32 dist[7];                         // +0xca0
    // Turn direction from the lean angle: -1, 0 or 1, mirrored while the board is flipped.
    int LeanDir() const
    {
        int r = 0;
        if (lean < lbl_80406F88 * -5.0f) r = -1;
        else if (lean > lbl_80406F88 * 5.0f) r = 1;
        if (flipped) r = -r;
        return r;
    }
};
extern "C" {
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
int fn_80119BE8(Pad*, int);
int Sfx_Play3D(const char*, Player*, float, float, S32*);
}
static inline float Abs(float x) { return __builtin_fabs(x); }
// Choose the locomotion animation of the board ride from the current one (kind in the low byte): lean and turn
// variants, slope variants, a hop when the ground rises or flattens, and the crouch while button 4 is held.
extern "C" void fn_80170520(Ride* s, float dt)
{
    Model* model = s->player->model;
    int id = model->anim->id;
    if (s->player->mode == 3) return;
    if (id == 0) {
        CAvatar_StartAnimation(s->player, 0x101, 0, 0, 0, 1);
        id = 0x101;
    }
    if (s->skip) {
        s->skip = 0;
        return;
    }
    if ((id & 0xff) != 6) s->maa4 = 1;
    if (s->grounded && !s->trick) {
        if (s->slope < -0.8f && s->rise > 0.0f && !s->m964) {
            s->rise -= dt * 15.0f;
            if (s->rise < 0.0f) s->rise = 0.0f;
        }
        if ((id & 0xff) == 2 || (id & 0xff) == 3) {
            float d = s->dist[3] - s->dist[0];
            if (d < -0.05f) CAvatar_StartAnimation(s->player, 0x1507, 0, 0, 0, 1);
            else if (d > 0.05f) CAvatar_StartAnimation(s->player, 0x1607, 0, 0, 0, 1);
            id = model->anim->id;
        }
        if ((id & 0xff) == 1) {
            if (s->rise != 0.0f) CAvatar_StartAnimation(s->player, 0x202, 0, 0, 0, 1);
        } else if ((id & 0xff) == 2) {
            int dir = s->LeanDir();
            if (dir < 0) {
                float t = Abs(s->turn);
                if (t > 0.8f) CAvatar_StartAnimation(s->player, 0x702, 0, 0, 0, 1);
                else if (t > 0.4f) CAvatar_StartAnimation(s->player, 0x502, 0, 0, 0, 1);
                else CAvatar_StartAnimation(s->player, 0x302, 0, 0, 0, 1);
            } else if (dir > 0) {
                float t = Abs(s->turn);
                if (t > 0.8f) CAvatar_StartAnimation(s->player, 0x802, 0, 0, 0, 1);
                else if (t > 0.4f) CAvatar_StartAnimation(s->player, 0x602, 0, 0, 0, 1);
                else CAvatar_StartAnimation(s->player, 0x402, 0, 0, 0, 1);
            } else {
                CAvatar_StartAnimation(s->player, 0x202, 0, 0, 0, 1);
            }
        } else if ((id & 0xff) == 3) {
            int dir = s->LeanDir();
            if (dir < 0) CAvatar_StartAnimation(s->player, 0x903, 0, 0, 0, 1);
            else if (dir > 0) CAvatar_StartAnimation(s->player, 0xa03, 0, 0, 0, 1);
            else CAvatar_StartAnimation(s->player, 0xb03, 0, 0, 0, 1);
        }
        int falling = s->fall < -10.0f;
        float hop = 0.0f;
        if ((id & 0xff) != 8 && (id & 0xff) != 6) {
            if (s->rise < 2.5f && s->rise > -0.5f && s->slope > 0.8f) hop = 6.0f;
            else if (s->slope >= 0.0f && Abs(s->fall) < 15.0f && Abs(s->rise) < 6.0f) hop = 8.0f;
        }
        int ok = 1;
        if (hop <= 0.0f || s->hopTime > 0.0f) ok = 0;
        if (s->m964 && falling) ok = 0;
        if (ok) {
            CAvatar_StartAnimation(s->player, 0x1a08, 0, 0, 0, 1);
            s->rise += hop;
            Sfx_Play3D("hop_on_board", s->player, 1.0f, 0.0f, 0);
            s->hopTime = 1.0f;
        }
    }
    if (fn_80119BE8(s->player->pad, 4) && (id & 0xff) == 2) CAvatar_StartAnimation(s->player, 0xb03, 0, 0, 0, 1);
}
