#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
void fn_80100F10(char*, float, float);
float acosf(float);                // acos
}
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float ACos(float c)
{
    if (!(c >= -1.0f)) c = -1.0f;
    if (!(c <= 1.0f)) c = 1.0f;
    return acosf(c);
}
struct Rot33 : Mtx33 {
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Player { char pad[0x34]; Vec3f pos; Rot33 rot; };
struct Cam { char pad[0x10]; GP(Player) player; char p14[0x18]; Vec3f eye; char p38[0x15c]; S32 on; };
// Camera mode start: the eye's bearing around the player relative to straight behind it: pi - angle between the
// flattened eye offset and the player's forward axis, signed by the side (right axis), handed to fn_80100F10.
extern "C" void fn_80101C5C(Cam* s)
{
    Vec3f d = s->eye;
    Player* p = s->player;
    d -= p->pos;
    SetY(d, 0.0f);
    NormFast(d);
    Vec3f fwd;
    fwd = p->rot.Fwd();
    SetY(fwd, 0.0f);
    NormFast(fwd);
    Vec3f right;
    right = p->rot.Right();
    SetY(right, 0.0f);
    float c = Dot(d, fwd);
    float side = Dot(d, right);
    if (!(c <= 1.0f)) c = 1.0f;
    if (!(c >= -1.0f)) c = -1.0f;
    float ang = lbl_80406F68 - ACos(c);
    if (!(side >= 0.0f)) ang = -ang;
    fn_80100F10((char*)s, ang, 1.0f);
    s->on = 1;
}
