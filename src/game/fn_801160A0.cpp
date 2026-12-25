#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x34]; Vec3f pos; char p40[0x40]; GP(char) model; };
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int ts_PopInt(char*, int);
extern "C" int CActor_GetBoneMatrix(Obj*, const char*, U8*);
extern "C" Vec3f CActor_GetBonePos(Obj*, int);
extern "C" int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" void AvatarShowParticleEffect(Obj* p, int i)
{
    S32 own = 1;
    char* h = ts_PopString(p->model, i, &own);
    Vec3f v;
    switch (ts_PopInt(p->model, i)) {
    case 0:
    default:
        v = p->pos;
        break;
    case 1: {
        U8 b;
        CActor_GetBoneMatrix(p, "rattle", &b);
        v = CActor_GetBonePos(p, b);
        Vec3f& r = v;
        r.y = p->pos.y;
        break;
    }
    }
    ParticleEffect_Spawn(h, &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    own = 0;
}
