#include "port/types.h"
#include "math/vec.h"
struct Rot33 {
    F32 m[9];
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Obj { char pad[0x34]; Vec3f pos; Rot33 rot; };
struct Ovr { char pad[0x10]; GP(Obj) player; char p14[0xc]; Vec3f look, eye; };
struct Level { char pad[4]; S32 id; };
struct Game { char pad[0x3a0]; GP(Level) level; };
extern "C" GP(Game) const gWorld;            // game globals
static inline void AddY(Vec3f& v, float k) { v.y += k; }
// Chase camera placement: look-at (s+0x20) = player position + 1 up; eye (s+0x2c) = player position - 3 * forward +
// 2 * up of the player's matrix (twice as far back and look-at 2 up in level 0x21), then moved only half way from
// its previous value.
extern "C" void fn_80102AF0(Ovr* s)
{
    Vec3f old = s->eye;
    s->look = s->player->pos;
    Vec3f right, fwd, up;
    fwd = s->player->rot.Fwd();
    up = s->player->rot.Up();
    right = s->player->rot.Right();
    up *= 2.0f;
    fwd *= -3.0f;
    s->eye = s->look + fwd;
    s->eye = s->eye + up;
    up *= 4.0f;
    if (gWorld->level->id == 0x21) {
        s->eye = s->eye + fwd;
        AddY(s->look, 1.0f);
        AddY(s->look, 1.0f);
    } else {
        AddY(s->look, 1.0f);
    }
    Vec3f d = s->eye - old;
    d *= 0.5f;
    s->eye = old + d;
}
