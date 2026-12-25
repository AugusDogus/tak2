#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Player;
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern TypeId kClass_Pickup[], lbl_803C5D3C[];
int Contact__GetPlane(void*, Vec3f*, Vec3f*);   // out a2=3 a3=3
void AvatarSetScriptVarFloat(Player*, const char*, float, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
float atan2f(float, float);         // atan2
float cosf(float);                // cos
float sinf(float);                // sin
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a), c = cosf(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Obj { U32 type; };
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct Machine { char p0[0x2824]; S32 busy; };
struct Player {
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    char p70[0x36c - 0x70];
    F32 yaw;
};
struct State { GP(Player) pl; char p4[0xec]; GP(Machine) sm; };
extern "C" void fn_80137EC0(Machine*, Obj*, void*);
// Player state contact handler: running into a wall (contact normal within 0.9 of horizontal, closing speed above 1)
// turns the player to face the wall, keeps the contact point fixed in body space across the turn, backs off 0.01 along
// the normal and starts the wall action. Objects of two types and a busy state machine (+0x2824) are ignored. The
// contact is always passed on to the state machine (s+0xf0).
extern "C" void fn_80129620(State* s, Obj* other, void* c)
{
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, n);
    if (!IsType(other, kClass_Pickup) && !IsType(other, lbl_803C5D3C) && s->sm->busy == 0 && Contact__GetPlane(c, &p, &n) &&
        n.y > -0.9f && n.y < 0.9f && Dot(n, s->pl->vel) < -1.0f) {
        Vec3f local = MulCol(s->pl->rot, p - s->pl->pos);
        s->pl->yaw = Atan2(-n.x, -n.z);
        SetRotY(s->pl->rot, s->pl->yaw);
        s->pl->pos = p - local * s->pl->rot;
        s->pl->pos += n * 0.01f;
        AvatarSetScriptVarFloat(s->pl, "sinWallAngle", __builtin_fabsf(n.y), 0);
        CAvatar_StartAnimation(s->pl, 0x1c00, 1, 0, 0, 1);
    }
    fn_80137EC0(s->sm, other, c);
}
