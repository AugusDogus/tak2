#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
void fn_8015DD10(char*, int);
float atan2f(float, float);         // atan2
}
struct Updraft { S32 id; F32 bottom, top; Vec3f pos; };
struct Slot { char pad[4]; virtual void Set(void* v); virtual void Get(Updraft* v); };   // +0x8, +0x10
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x3ac];
    GP(Slot) slot;
};
struct Glider {
    char p0[0x6ac];
    S32 f6ac;
    F32 turn, turnRate;
    char p6b8[0xc];
    F32 speed, speedRate;
    char p6cc[0x14];
    S32 seeking;
    Vec3f want;
    void SetTurn(float v, float rate) { f6ac = 0; turn = v; turnRate = rate; }
    void SetSpeed(float v, float rate) { speed = v; speedRate = rate; }
    void Seek(const Vec3f& v) { seeking = 1; want = v; }
    void StopSeek() { seeking = 0; Zero(want); }
};
struct State {
    GP(Player) pl;
    char p4[0xec];
    GP(Glider) glider;
    char pf4[0x3c];
    S32 centred;
    char p134[0x24];
    F32 maxTurn, maxClimb, climbRate, turnRate;
};
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float LenSqXZ(const Vec3f& v) { return v.x * v.x + v.z * v.z; }
// Squirrel updraft state, stick handling. Until centred (s+0x130) the glider is pulled toward the updraft's axis
// (record from the player's slot +0x3ec: bottom / top heights and position): wanted velocity = 2 * unit offset while
// more than 0.2 away horizontally and the column is at least 1 high, else it is centred. Centred: fn_8015DD10(pl +
// 0x371c, 1) and the stick drives the turn rate (sx) and the climb (sy).
extern "C" void fn_80156AD4(State* s, float sx, float sy)
{
    Vec3f d;
    PORT_TEMP0(Updraft, up);
    s->pl->slot->Get(&up);
    if (!s->centred) {
        d = up.pos - s->pl->pos;
        Yaw(d);
        if (!(LenSqXZ(d) <= 0.2f * 0.2f) && !(up.top - up.bottom < 1.0f)) {
            d.Normalize();
            d = d * 2.0f;
            s->glider->Seek(d);
            s->glider->SetTurn(-sx * s->maxTurn, s->turnRate);
        } else {
            s->glider->StopSeek();
            s->glider->SetTurn(-sx * s->maxTurn, s->turnRate);
            s->glider->SetSpeed(0.0f, 0.1f);
            s->centred = 1;
        }
    } else {
        fn_8015DD10((char*)(GP(Player))s->pl + 0x371c, 1);
        if (!(__builtin_fabsf(sx) >= 0.0001f)) sx = 0.0f;
        s->glider->SetTurn(-sx * s->maxTurn, s->turnRate);
        s->glider->SetSpeed(sy * s->maxClimb, s->climbRate);
    }
}
