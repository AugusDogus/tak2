// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" F32 lbl_803D5278[];                  // frame time
extern "C" F32 lbl_80406F88;                    // degrees to radians
extern "C" F32 lbl_80406F8C;                    // radians to degrees
extern "C" F32 lbl_80406F68;                    // pi
extern "C" F32 lbl_80406F6C;                    // 2 pi
struct NodeId { U8 id; char p1[4]; };
struct Frog {
    char p0[0x30];
    VS8(a) VS8(b) VS1(c) virtual void F17(); VS2(d) virtual void F20();
};
struct FrogBody : Frog { Vec3f pos; Mtx33 rot; Vec3f vel; char p70[0x230]; F32 pitch, yaw; };
struct Tip { char p0[0xa]; S16 anim; };
struct Model { char p0[0xf0]; GP(Tip) tip; };
struct Player { char p0[0x34]; Vec3f pos; char p40[0x40]; GP(Model) model; char p84[0x2e8]; F32 yaw; char p370[0x5ff4]; GP(FrogBody) frog; };
struct Tongue { char p0[0x27f8]; F32 f27f8; char p27fc[0x28]; S32 f2824; };
struct Ride { GP(Player) pl; char p4[0xec]; GP(Tongue) tongue; char pf4[0x40]; U32 flags; };
extern "C" {
int fn_8023B958(Player*, const char*, NodeId*);     // node index by name
Vec3f fn_8023BF5C(Player*, int);                // node position
void fn_80205680(FrogBody*, float);             // set yaw
int fn_801187FC(Player*, int, int, int, int, int);
void fn_801E2328(FrogBody*, Vec3f*);            // set position
void fn_801B74A0(Vec3f*, Vec3f*, float, float); // point at a heading (degrees) and distance
void fn_80131CCC(Tongue*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Walk the frog toward its target position/heading (flags +0x134: 1 follow the target, 0x10
// approach a point, 0x200 hold): move the goal point (+0x6364 object) a fraction of the way each
// step, ease the target's heading toward ours, and update the target object.
extern "C" void fn_80141508(Ride* s)
{
    float dt = lbl_803D5278[0];
    float step;
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, q);
    Vec3f d;
    PORT_TEMP0(NodeId, node);
    if (s->flags & 1) {
        p = s->pl->pos;
        q = s->pl->frog->pos;
        step = dt * 0.45f;
        float rate = lbl_80406F88 * 60.0f;
        float turn = rate * dt;
        fn_8023B958(s->pl, "pelvis", &node);
        Vec3f at = fn_8023BF5C(s->pl, node.id);
        SetY(p, at.y - 0.25f);
        if (s->flags & 4) {
            q = p;
            fn_80205680(s->pl->frog, s->pl->yaw);
            if (s->tongue->f27f8 != 0.0f && s->tongue->f2824 && s->pl->model->tip->anim != 0x1802)
                fn_801187FC(s->pl, 0x1802, 0, 0, 0, 1);
        } else {
            s->pl->frog->vel.Set(0.0f, 0.0f, 0.0f);
            d = q - p;
            if (__builtin_fabsf(d.x) > 0.02f) {
                if (d.x > 0.0f) q.x -= step;
                else q.x += step;
            }
            if (__builtin_fabsf(d.z) > 0.02f) {
                if (d.z > 0.0f) q.z -= step;
                else q.z += step;
            }
            float yaw = WrapPi(s->pl->yaw);
            float cur = WrapPi(s->pl->frog->yaw);
            float diff = cur - yaw;
            if (__builtin_fabsf(diff) > lbl_80406F88 * 5.0f) {
                if (diff > 0.0f) cur -= turn;
                else cur += turn;
                fn_80205680(s->pl->frog, cur);
            }
        }
        fn_801E2328(s->pl->frog, &q);
        s->pl->frog->F20();
        s->pl->frog->F17();
    } else if (s->flags & 0x10) {
        p = s->pl->pos;
        q = s->pl->frog->pos;
        PORT_TEMP0(Vec3f, goal);
        Vec3f zero;
        step = dt * 3.0f;
        fn_801B74A0(&p, &goal, s->pl->yaw * lbl_80406F8C, 1.25f);
        d = q - goal;
        Zero(zero);
        if (__builtin_fabsf(d.x) > 0.2f) {
            if (d.x > 0.0f) q.x -= step;
            else q.x += step;
        }
        if (__builtin_fabsf(d.z) > 0.2f) {
            if (d.z > 0.0f) q.z -= step;
            else q.z += step;
        }
        if (__builtin_fabsf(d.x) < 0.2f && __builtin_fabsf(d.z) < 0.2f) s->flags &= ~0x10;
        fn_801E2328(s->pl->frog, &q);
    } else if (!(s->flags & 0x200)) {
        s->pl->frog->vel.Set(0.0f, 0.0f, 0.0f);
    }
    fn_80131CCC(s->tongue);
}
