#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_803D527C[];
extern "C" void CMover_MoveForward(char*, float);
extern "C" int ParticleEffect_Spawn(const char* name, Vec3f* pos, Vec3f*, int, int, float, float, int, float, float, int, int, int, int);
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" int Sfx_Play3DAtPos(const char*, Vec3f*, int);
struct S { char p0[0x824]; S32 kind; char p828[0x91c-0x828]; F32 f91c; char p920[0x960-0x920]; S32 f960; F32 f964; char p968[0xa20-0x968]; S32 fa20, fa24, fa28, fa2c; F32 fa30, fa34; };
extern "C" int fn_800B773C(S* p, Vec3f* a, Vec3f* b)
{
    if (p->kind != 0) return 1;
    if (p->kind == 0) {   // redundant test: keeps the early return a separate block, as in retail
    p->fa28 = 1;
    p->fa30 = p->f91c;
    p->fa34 = 0.0f;
    p->fa24 = 1;
    p->fa20 = 0;
    CMover_MoveForward((char*)p, 0.0f);
    ParticleEffect_Spawn("rhino_hit", a, b, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    CActor_StartAnimation((char*)p, 0xa00, 1, 0, 0);
    Sfx_Play3DAtPos("Shield_Hit", (Vec3f*)((char*)p + 0x34), 0);
    p->f960 = 1;
    p->f964 = lbl_803D527C[0];
    return 1;
    }
}
