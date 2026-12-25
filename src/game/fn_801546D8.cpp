#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Object { U32 type; };
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
    char p70[0x2fc];
    F32 yaw;                             // +0x36c
    char p370[0x3f30];
    S32 onWall;                          // +0x42a0
};
struct Swing {
    GP(Actor) owner;
    S32 f4;
    GP(char) rope;
};
extern "C" {
extern TypeId lbl_803C5C5C[];
extern F32 lbl_80406F68;                 // pi
int Contact__GetPlane(char*, Vec3f*, Vec3f*);  // out a2=3 a3=3
void fn_80153B50(char*);
float atan2f(float, float);         // atan2
float sinf(float);                // sin
float cosf(float);                // cos
void AvatarSetScriptVarFloat(Actor*, const char*, float, int);
int CAvatar_StartAnimation(Actor*, int, int, int, int, int);
}
static inline bool IsType(Object* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
// world to local: the rows of the rotation are the axes
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& d)
{
    return Vec3f(d.x * M.m[0] + d.y * M.m[1] + d.z * M.m[2],
                 d.x * M.m[3] + d.y * M.m[4] + d.z * M.m[5],
                 d.x * M.m[6] + d.y * M.m[7] + d.z * M.m[8]);
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c;
    r.m[1] = 0.0f;
    r.m[2] = -s;
    r.m[3] = 0.0f;
    r.m[4] = 1.0f;
    r.m[5] = 0.0f;
    r.m[6] = s;
    r.m[7] = 0.0f;
    r.m[8] = c;
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

// Collision callback: the item hit a wall (normal n at contact pt); bounce-free "stick" onto it
// when it was moving into the wall, and face along the wall.
extern "C" void fn_801546D8(Swing* p, Object* o, char* contact)
{
    if (IsType(o, lbl_803C5C5C)) {
        Vec3f pt, n;
        if (Contact__GetPlane(contact, &pt, &n) && !(__builtin_fabsf(n.y) > 0.9f)) {
            Vec3f v = p->owner->vel;
            v.Normalize();
            if (!(Dot(n, v) > -0.8f)) {
                fn_80153B50(p->rope);
                Vec3f grip = MulCol(p->owner->rot, pt - p->owner->pos);
                p->owner->yaw = Atan2(-n.x, -n.z);
                SetRotY(p->owner->rot, p->owner->yaw);
                p->owner->pos = pt - grip * p->owner->rot;
                p->owner->pos += n * 0.01f;
                Zero(p->owner->vel);
                AvatarSetScriptVarFloat(p->owner, "sinWallAngle", __builtin_fabsf(n.y), 0);
                CAvatar_StartAnimation(p->owner, 0x1c00, 1, 0, 0, 1);
                p->owner->onWall = 1;
            }
        }
    }
}
