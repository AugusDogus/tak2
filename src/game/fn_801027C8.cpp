#include "port/types.h"
#include "math/vec.h"
struct Rot33 : Mtx33 {
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Player { char pad[0x34]; Vec3f pos; Rot33 rot; };
struct Cam { char pad[0x10]; GP(Player) player; char p14[0xc]; Vec3f look, eye; };
static inline void AddY(Vec3f& v, float k) { v.y += k; }
// Chase camera placement, wider variant of fn_80102AF0: look-at = player position + 1 up; eye = player position
// - 4.5 * forward + 2 * up of the player's matrix, moved only half way from its previous value.
extern "C" void fn_801027C8(Cam* s)
{
    Vec3f prev = s->eye;
    Vec3f right, fwd, up;
    s->look = s->player->pos;
    fwd = s->player->rot.Fwd();
    up = s->player->rot.Up();
    right = s->player->rot.Right();
    up *= 2.0f;
    fwd *= -4.5f;
    s->eye = s->look + fwd;
    s->eye = s->eye + up;
    up *= 0.5f;
    AddY(s->look, 1.0f);
    Vec3f d = s->eye - prev;
    d *= 0.5f;
    s->eye = prev + d;
}
