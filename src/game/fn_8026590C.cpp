// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "math/vec.h"
struct Emitter { char pad[4]; F32 sy; F32 sxz; S32 p0; S32 p1; F32 c0; F32 c1; F32 c2; F32 c3; F32 c4; F32 c5; U32 cnt; };
struct In { char pad[4]; Vec3f p; };
struct Particle { Vec3f pos; Vec3f vel; F32 a; F32 b; F32 c; F32 d; };
extern "C" {
int fn_8020CB54(int, int);
float fn_8020CAB0(void);
float fn_8020CA60(void);
}
static inline void Zero(Vec3f& v) { v.Set(0.0f, 0.0f, 0.0f); }
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
extern "C" int fn_8026590C(Emitter* s, In* in, unsigned now, Particle* r)
{
    if (now < s->cnt) return 0;
    s->cnt = now + fn_8020CB54(s->p0, s->p1);
    r->pos = in->p;
    r->pos += Vec3f(fn_8020CAB0() * s->sxz, fn_8020CA60() * s->sy, fn_8020CAB0() * s->sxz);
    Zero(r->vel);
    r->a = Clamp(s->c0 + fn_8020CAB0() * s->c1 * s->c0, 0.0f, 1.0f);
    r->b = s->c2 + fn_8020CAB0() * s->c3 * s->c2;
    r->c = s->c4;
    r->d = s->c5;
    return 1;
}
