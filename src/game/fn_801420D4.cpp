#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80406F8C;
extern "C" void fn_80142464(void);
struct Ob { char p0[0x4f4]; S32 f4f4; char p4f8[0x534 - 0x4f8]; F32 f534; };
struct Pl { char p0[0x36c]; F32 yaw; char p370[0x6364 - 0x370]; GP(Ob) held; };
struct S { GP(Pl) pl; char p4[0x130]; U32 flags; };
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Task { GP(Ob) ob; F32 x, y, z;
 };
extern "C" void MathUtil__OffsetPointXZByAngle(float, float, const Vec3f&, Vec3f*);
extern "C" GP(Task)* fn_801BBF5C(void (*)(void), int, int, int, int, int, int);
extern "C" void MoveSheepFromTarget(S* p) {
    p->flags = (p->flags & ~1) | 0x10;
    Vec3f o;
    Vel v; v.Zero();
    MathUtil__OffsetPointXZByAngle(p->pl->yaw * lbl_80406F8C, 0.5f, v, &o);
    p->pl->held->f534 = -20.0f;
    p->pl->held->f4f4 = 0;
    GP(Task)* r = fn_801BBF5C(fn_80142464, 0, 0x1b000004, 1, 0x1000, 0xc0, 0);
    (*r)->ob = p->pl->held;
    float x = o.x;
    (*r)->x = x;
    (*r)->y = 6.5f;
    (*r)->z = o.z;
}
