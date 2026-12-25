#include "port/types.h"
// ppcdiff-plain: off the original reads an uninitialised stack Vec3f for g->0x6c outside 0..2 (undefined behaviour); only the defined modes are compared
// ppcdiff-run: PPC_RET=fn_8026837C=0x91100000 PPC_POKE=0x9110006c=0
// ppcdiff-run: PPC_RET=fn_8026837C=0x91100000 PPC_POKE=0x9110006c=1
// ppcdiff-run: PPC_RET=fn_8026837C=0x91100000 PPC_POKE=0x9110006c=2
#include "math/vec.h"
#include "game/vtab.h"
struct Occluder;
struct View;
static inline bool IsZero(float f) { return !(__builtin_fabsf(f) >= 0.0000001f); }
// The ear: its view matrix, position and velocity.
struct Listener { GP(View) view; Vec3f pos; char pad[4]; Vec3f vel; };
struct World {
    char pad[0x60];
    VS8(a) VS8(b) VS7(c) virtual Listener* Nearest(Vec3f* p);
};
struct Params {
    char pad[8];
    F32 maxDist, cone;
    S32 f10, doppler;
    F32 dopplerRange;
    char pad1c[4];
    GP(Occluder) occluder;
    S32 hiddenDelay, clearDelay;
};
static inline Vec3f& Self(Vec3f& v) { return v; }
// Matrix times column vector.
static inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// The frame a sound is placed in: none, a referenced matrix and origin, or its own.
struct Frame {
    char pad[0x20];
    GP(World) world;
    char pad24[0x1c];
    Params params;
    S32 mode;
    Mtx33 rot;
    GP(Mtx33) rotRef;
    Vec3f origin;
    GP(Vec3f) originRef;
    GP(Vec3f) velRef;
    Vec3f PosToWorld(const Vec3f& v)
    {
        if (mode == 0) return v;
        if (mode == 1) return (v * *rotRef).Ref() + *originRef;
        if (mode == 2) return (v * rot).Ref() + origin;
        return v;
    }
    Vec3f VelToWorld(const Vec3f& v)
    {
        Vec3f r;
        if (mode == 0) r = v;
        else if (mode == 1) r = *rotRef * v;
        else if (mode == 2) r = rot * v;
        if (velRef) Self(r) += *velRef;
        return r;
    }
};
struct Format { S32 kind, pad; U32 rate; };
struct Clip { char pad[0x14]; GP(Format) format; };
struct Emitter {
    char pad[8];
    GP(Clip) clip;
    char padc[0x4c];
    Vec3f pos, vel;
    GP(Vec3f) posRef;
    GP(Vec3f) velRef;
    Vec3f worldPos, worldVel;
    F32 f90, f94, range;
    F32 distGain, coneGain, pitch, occA, occB;
    U32 nextCheck;
};
extern "C" {
Frame* fn_8026837C(Emitter* o);
float fn_80267CA8(Emitter* o);
float fn_80267C38(Emitter* o);
int fn_8026B1E8(View* view, Vec3f* pos, F32* o1, F32* o2, float a, float b, float c);
int fn_8026B0D8(Occluder* p, Vec3f* pos, Vec3f* ear, F32* a, F32* b);
int fn_8026849C(Emitter* o);
float fn_8026AF38(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d, float gain, float range);
float fn_8030BD0C(float);
}
// Moves an emitter into world space, finds the ear that hears it and computes its gains, occlusion and pitch.
// Returns whether it is audible.
extern "C" int fn_80267DC0(Emitter* o, U32 now)
{
    if (o->posRef) o->pos = *o->posRef;
    if (o->velRef) o->vel = *o->velRef;
    Frame* g = fn_8026837C(o);
    o->worldPos = g->PosToWorld(o->pos);
    o->worldVel = g->VelToWorld(o->vel);
    Listener* ear = g->world->Nearest(&o->worldPos);
    Params* p = &g->params;
    float range = IsZero(o->range) ? p->maxDist : o->range;
    float inner = range * fn_80267CA8(o);
    float cone = p->cone;
    cone *= 1.0f - fn_80267C38(o);
    int audible = fn_8026B1E8(ear->view, &o->worldPos, &o->coneGain, &o->distGain, cone, inner, range);
    Occluder* occ = p->occluder;
    if (audible && occ) {
        if (!now || now > o->nextCheck) {
            fn_8026B0D8(occ, &o->worldPos, &ear->pos, &o->occA, &o->occB);
            int delay = fn_8026849C(o) ? p->hiddenDelay : p->clearDelay;
            if (delay) o->nextCheck = now + delay;
        }
        audible = __builtin_fabsf(o->occA) >= 0.0000001f;
    }
    if (!p->doppler || !o->clip || !audible) {
        o->pitch = 0.0f;
    } else {
        float rate = o->clip->format->rate;
        o->pitch = fn_8030BD0C(fn_8026AF38(&o->worldPos, &o->worldVel, &ear->pos, &ear->vel, rate, p->dopplerRange) / rate) * 39.863136f;
    }
    return audible;
}
