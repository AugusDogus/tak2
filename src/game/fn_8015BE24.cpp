#include "port/types.h"
#include "math/vec.h"
struct Node { U16 w0; U16 flags; int Flags() const { return flags; } };
struct Object {
    char pad[0x34];
    Vec3f pos;                           // +0x34
    char pad40[0x80 - 0x40];
    GP(Node) node;                       // +0x80
    const Vec3f& Pos() const { return pos; }
    int Dead() const { return node->flags & 1; }
    bool Dead2() const { return (node->flags & 1) != 0; }
 int Dead3() const { if (node->flags & 1) return 1; return 0; }
};
struct Puff { S32 fx; F32 life; F32 height; Vec3f vel; GP(Object) target; };   // 0x1c bytes
struct Flight {
    GP(Object) owner;
    char pad4[0x128 - 4];
    S32 breaks;                          // +0x128
    char pad12c[0x134 - 0x12c];
    Vec3f hitPos;                        // +0x134
    S32 sound;                           // +0x140
    F32 soundTime;                       // +0x144
    Puff puffs[32];                      // +0x148
    S32 active;                          // +0x4c8
};
extern "C" {
extern Vec3f lbl_803D613C;               // zero vector
Vec3f fn_80294D1C(int fx);               // effect position
int Emitter__SetWorldPosition(int fx, Vec3f* p);       // set position
int ParticleEmitter_Kill(int fx);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
int Sound__Play3DWithVolumePitch(const char*, Vec3f*, int, S32*, float, float);
void SfxLoop_Stop(S32*);
Object* fn_8002F2A4(S32* states, int n, Vec3f* pos, int);
void fn_8008D7F0(Object*, Vec3f*);        // break an object
}
inline Object* FindNear(S32 state, Vec3f q) { return fn_8002F2A4(&state, 1, &q, 0); }
inline float Y(const Vec3f& v) { return v.y; }
inline float Z(const Vec3f& v) { return v.z; }
inline void SetY(Vec3f& v, float y) { v.y = y; }
// Thrown projectiles of a player power (32 records of 0x1c bytes at s+0x148: effect handle, life, floor height,
// velocity, intended target): ballistic flight down to the floor height, and at the end of life a splash (effect, sound
// handle s+0x140 for half a second, position s+0x134) that breaks the intended target within 0.4 and, when s+0x128,
// the nearest object of state 0xd0 within 1. s+0x4c8 stays set while any record is alive.
extern "C" void fn_8015BE24(Flight* s, float dt)
{
    if (s->active) {
        int live = 0;
        for (int i = 0; i < 32; i++) {
            if (s->puffs[i].fx == 0) continue;
            live++;
            Vec3f p = fn_80294D1C(s->puffs[i].fx);
            if (!(__builtin_fabsf(Y(p) - s->puffs[i].height) < 1e-7f)) {
                s->puffs[i].vel.y += dt * -9.8f;
                p += s->puffs[i].vel * dt;
                if (Y(p) < s->puffs[i].height) SetY(p, s->puffs[i].height);
                Emitter__SetWorldPosition(s->puffs[i].fx, &p);
            }
            s->puffs[i].life -= dt;
            if (s->puffs[i].life <= 0.0f) {
                
                ParticleEmitter_Kill(s->puffs[i].fx);
                s->puffs[i].fx = 0; live--;
                ParticleEffect_Spawn("BoomDustExp", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                s->hitPos = p;
                s->soundTime = 0.5f;
                if (s->sound == 0) Sound__Play3DWithVolumePitch("barrel_fuse_loop", &s->hitPos, 0, &s->sound, 0.5f, 0.0f);
                if (s->puffs[i].target) {
                    Vec3f d = p - s->puffs[i].target->pos;
                    if (d.x * d.x + d.z * d.z < 0.4f * 0.4f) fn_8008D7F0(s->puffs[i].target, &lbl_803D613C);
                }
                if (s->breaks) {
S32 state = 0xd0; Object* o; { Vec3f q = p; o = fn_8002F2A4(&state, 1, &q, 0); }
                    if (o && (o->node->flags & 1) == 0) {
                        Vec3f d = p - o->pos;
                        if ((d * d).Ref().Sum() < 1.0f) fn_8008D7F0(o, &lbl_803D613C);
                    }
                }
            }
        }
        s->active = live != 0;
    }
    if (s->sound) {
        s->soundTime -= dt;
        if (s->soundTime < 0.0f) SfxLoop_Stop(&s->sound);
    }
}
