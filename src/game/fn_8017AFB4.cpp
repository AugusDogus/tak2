#include "port/types.h"
#include "math/vec.h"
struct Rot33 : Mtx33 { Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); } };
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    Rot33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
};
struct Throne {
    char pad0[0x64];
    Vec3f vel;                           // +0x64
    char pad70[0x690 - 0x70];
    S32 moving;                          // +0x690
};
struct RideHandle { char pad0[0x538]; GP(Throne) throne; };
struct State { GP(Player) player; char pad4[0xec]; GP(RideHandle) ride; };
extern "C" {
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
void fn_800F38C0(Throne*);
int fn_8012A15C(RideHandle*, int);
int fn_80250BD4(Player*, void*);
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Player state: leaving the throne (state machine s+0xf0, throne at +0x538). A moving throne (+0x690) throws the
// rider off sideways: velocity = -0.7 * throne velocity + 7 along the player's right axis (flattened), on the side
// facing the throne's motion; a standing one just hands over its velocity. Then +2 up, the player lifted 0.5, and the
// mount link is dropped.
extern "C" void fn_8017AFB4(State* s)
{
    if (s->ride->throne->moving != 0)
        CAvatar_StartAnimation(s->player, 0x2d00, 1, 1, 0, 1);
    else
        CAvatar_StartAnimation(s->player, 0x300, 1, 1, 0, 1);
    fn_800F38C0(s->ride->throne);
    if (s->ride->throne->moving != 0) {
        Vec3f right;
        right = s->player->rot.Right();
        float side = Dot(right, Unit(s->ride->throne->vel));
        if (!(side >= 0.0f))
            right *= -1.0f;
        Self(right).y = 0.0f;
        right *= 7.0f;
        s->player->vel = s->ride->throne->vel * -0.7f + right;
        Self(s->player->vel).y += 2.0f;
        Self(s->player->pos).y += 0.5f;
    } else {
        s->player->vel = s->ride->throne->vel;
        Self(s->player->vel).y += 2.0f;
        Self(s->player->pos).y += 0.5f;
    }
    fn_8012A15C(s->ride, 0);
    fn_80250BD4(s->player, 0);
}
