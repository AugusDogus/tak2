// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1,0x92000000=0x92200000,0x92205bc4=0x92300000,0x92300084=0 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1,0x92000000=0x92200000,0x92205bc4=0x92300000,0x92300084=1 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=1 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x92000170=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92000170=1
#include "port/types.h"
#include "math/vec.h"
struct Rot {
    F32 m[9];
    Rot& operator=(const Rot& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Mode;
struct Modes { char pad[0x14]; };
extern "C" {
int fn_80214620(Modes*, int);      // camera mode switch
Mode* fn_8021467C(Modes*, int);    // camera mode object by id
void fn_800FC4D8(Mode*, U32);       // clear camera flags
void fn_800FE834(Mode*, int, float);
}
struct Cam {
    char pad[0x40];
    Vec3f pos; Rot rot;            // 0x40, 0x4c
    Modes modes;                   // 0x70
    S32 blend; F32 time, left;     // 0x84
    char p90[4];
    Vec3f fromPos; Rot fromRot;    // 0x94, 0xa0
    void SetMode(int id) {
        if (fn_80214620(&modes, id)) {
            left = 0.0f;
            if (blend) {
                left = time;
                fromPos = pos;
                fromRot = rot;
            }
        }
    }
};
struct Player { char pad[0x40]; Rot rot; char p64[0x5b60]; GP(Cam) cam; };
struct Charge { char pad[0x2824]; S32 on; };
static inline float X(const Vec3f& v) { return v.x * 0.1f; } static inline float Z(const Vec3f& v) { return v.z * 0.1f; }
static inline void AddX(Vec3f& v, float d) { v.x += d; } static inline void AddZ(Vec3f& v, float d) { v.z += d; }
struct State {
    GP(Player) o; char p4[0xec]; GP(Charge) charge; char pf4[0x68];
    Vec3f goal; F32 dist, yaw; S32 f170;
};
// Free-look nudge of a player component by the stick (sx, sy), unless the charge is enabled or +0x170 is
// clear: the camera goes to mode 10 (saving the view for blending), its flag 0x800000 is cleared and its
// second value set to 0.5; the goal moves by 0.1 per unit of stick along the player's right axis (negated
// sx) and forward axis (sy).
extern "C" void fn_801095B4(State* s, float sx, float sy)
{
    if (s->charge->on) return;
    if (!s->f170) return;
    Cam* cam = s->o->cam;
    cam->SetMode(0xa);
    Mode* m = fn_8021467C(&cam->modes, 0xa);
    fn_800FC4D8(m, 0x800000);
    fn_800FE834(m, 0, 0.5f);
    
    AddX(s->goal, -sx * X(s->o->rot.Right()));
    AddZ(s->goal, -sx * Z(s->o->rot.Right()));
    AddX(s->goal, sy * X(s->o->rot.Fwd()));
    AddZ(s->goal, sy * Z(s->o->rot.Fwd()));
}
