// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0x9a4=1 PPC_RET=fn_8006687C=0x92000000
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0x9a4=1 PPC_RET=fn_8006687C=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.0 PPC_POKE=a1+0x9a4=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0x9a4=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=f1=0.5 PPC_POKE=a1+0x9a4=1 PPC_RET=fn_8006687C=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x9a4=1 PPC_RET=fn_8006687C=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
char* fn_8006687C(void*, Vec3f*, Vec3f*);                 // in a2=3 out a3=1   target near point (distance^2 out)
void fn_800E0774(char* p, char* tgt, float d2);           // approach the target
float fn_800E1280(char* p);                               // strength
void fn_800E0B30(char* p, F32* v, float health);          // in a2=1   break check (the health is passed too, unused by the callee)
void fn_800E0874(char* p, char* tgt, float dist, float mass);
void fn_800E0B6C(char* p, char* tgt, float dist, float mass);
char* fn_800E0E20(char* p, float* out, Vec3f* at);        // out a2=1 in a3=3   nearest obstacle (distance out)
void fn_800E0F40(char* p, int on, float d2, float mass, Vec3f* dir);
void fn_800DB1B8(char*, float);                           // group step
extern GP(char) lbl_80404F64;                             // game globals
extern const float lbl_8035D6AC[];                        // 1e-7
}
struct Target { char pad[4]; VS1(a) virtual void Health(float* out); };   // +0x3f4 of a target
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Swarm update (mass in f1): when active (+0x9a4) and the mass is not negligible, the target nearest the position
// (+0x34) is approached, its health compared with the swarm strength (break check with the difference), and the
// two attraction forces applied; then the nearest obstacle repels, and the group steps.
extern "C" void fn_800DFAA8(char* p, float mass)
{
    if (F(S32, p, 0x9a4) == 0) return;
    if (!(Fabs(mass) < lbl_8035D6AC[0])) {
        Vec3f at = F(Vec3f, p, 0x34);
        float d2;
        char* tgt = fn_8006687C(lbl_80404F64, &at, (Vec3f*)&d2);
        if (tgt != 0) {
            fn_800E0774(p, tgt, d2);
            float health;
            F(GP(Target), tgt, 0x3f4)->Health(&health);
            float str = fn_800E1280(p);
            float diff = str - health;
            fn_800E0B30(p, &diff, health);
            fn_800E0874(p, tgt, d2, mass);
            fn_800E0B6C(p, tgt, d2, mass);
        }
        float od;
        char* obs = fn_800E0E20(p, &od, &at);
        fn_800E0F40(p, (int)PORT_ADDR(obs), od, mass, &at);
    }
    fn_800DB1B8(p + 0x7c8, mass);
}
