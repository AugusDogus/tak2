#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
struct Vec3f { F32 x, y, z; void Set(float a, float b, float c) { x = a; y = b; z = c; } };
struct Vec2f { F32 x, y; void Set(float a, float b) { x = a; y = b; } };
extern "C" Vec3f lbl_803DA594[4];          // unit quad corners
extern "C" Vec2f lbl_803DA5C4[4];          // unit quad texture coordinates
extern "C" Vec3f lbl_803DA624[12];         // unit circle in xy, 30 degree steps
// Static initialisation of the TU's constant tables (priority 0xffff; nothing to destroy).
extern "C" void fn_802C120C(int init, int prio)
{
    if (prio != 0xffff || !init) return;
    Vec3f* q = lbl_803DA594;
    q->Set(0.0f, 0.0f, 0.0f); q++;
    q->Set(1.0f, 0.0f, 0.0f); q++;
    q->Set(1.0f, 1.0f, 0.0f); q++;
    q->Set(0.0f, 1.0f, 0.0f);
    Vec2f* t = lbl_803DA5C4;
    t->Set(0.0f, 0.0f); t++;
    t->Set(1.0f, 0.0f); t++;
    t->Set(1.0f, 1.0f); t++;
    t->Set(0.0f, 1.0f);
    Vec3f* c = lbl_803DA624;
    c->Set(1.0f, 0.0f, 0.0f); c++;
    c->Set(0.866f, 0.5f, 0.0f); c++;
    c->Set(0.5f, 0.866f, 0.0f); c++;
    c->Set(0.0f, 1.0f, 0.0f); c++;
    c->Set(-0.5f, 0.866f, 0.0f); c++;
    c->Set(-0.866f, 0.5f, 0.0f); c++;
    c->Set(-1.0f, 0.0f, 0.0f); c++;
    c->Set(-0.866f, -0.5f, 0.0f); c++;
    c->Set(-0.5f, -0.866f, 0.0f); c++;
    c->Set(-0.0f, -1.0f, 0.0f); c++;
    c->Set(0.5f, -0.866f, 0.0f); c++;
    c->Set(0.866f, -0.5f, 0.0f);
    for (int i = 0; i < 32; i++) {}
}
