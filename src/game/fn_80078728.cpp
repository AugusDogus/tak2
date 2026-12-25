#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
struct Mover { char pad[0x50]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual float Damage(); virtual float Force(); };
struct Actor { S32 id; char pad4[0x30 - 4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void Hit(int, void*, float, float, Vec3f*, Vec3f*, Vec3f*, int*, char*); };
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual Actor* GetActor(); };
struct Body { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual Vec3f VelocityAt(Vec3f*); };
extern "C" {
extern TypeId kClass_Missile[], kClass_Enemy[], kClass_Avatar[], kClass_Fighter[], kClass_Mover[], kClass_Catapult[];
extern char gEvents[];
void CEventDispatcher_SendTo(char*, int, int, char*, int);
void fn_8007FA3C(char*);
void fn_8008462C(char*, int, float);
}
#define KIND(p) (**F(GP(S32)*, p, 0x34c))
struct V3i { S32 x, y, z; };
static inline int Is(S32 id, const TypeId* t) { return (id & t->mask) == t->val; }
static inline const Vec3f& Vel(char* o) { return F(Vec3f, o, 0x64); }
static inline void Record(char* o, Vec3f* pt, Vec3f* nrm, Actor* a)
{
    F(int, o, 0x42c) = 1;
    F(V3i, o, 0x430) = *(V3i*)pt;
    F(V3i, o, 0x43c) = *(V3i*)nrm;
    F(Actor*, o, 0x448) = a;
}
// Hit handler: ignore own owner, same-kind and friendly actors; otherwise apply the hit to the actor
// (destroying this object when it reports so), or bounce/impact-sound on the world (owns its literals).
extern "C" void fn_80078728(char* o, Target* x, Vec3f* pt, Vec3f* nrm, char* col)
{
    if (F(unsigned, F(char*, o, 0x36c), 0x60) & 0x400) return;
    Actor* a = 0;
    if (F(int, o, 0x44c)) return;
    if (x) a = x->GetActor();
    if (a) {
        if (a == F(Actor*, o, 0x374)) return;
        if (KIND(o) == 0x59 && Is(a->id, kClass_Missile) && KIND(a) == 0x59) return;
        if (KIND(o) == 0x62 && Is(a->id, kClass_Missile) && KIND(a) == 0x62) return;
        if (Is(a->id, kClass_Enemy) && (F(int, a, 0x898) == 4 || F(int, a, 0x898) == 2)) return;
        if (KIND(o) == 0x35 && !Is(a->id, kClass_Avatar) && !Is(a->id, kClass_Fighter)) return;
        if (Is(a->id, kClass_Mover)) {
            if (F(Actor*, a, 0x578) == F(Actor*, o, 0x374)) return;
        } else if (Is(a->id, kClass_Catapult)) {
            if (F(Actor*, a, 0x2bbc) == F(Actor*, o, 0x374)) return;
        }
        F(int, o, 0x450) = 1;
        int res = 0;
        if (F(int, o, 0x424) == 1)
            a->Hit(F(int, o, 0x374), F(Mover*, o, 0x34c), F(float, o, 0x428), F(Mover*, o, 0x34c)->Force(), pt, nrm, &F(Vec3f, o, 0x64), &res, col);
        else
            a->Hit(F(int, o, 0x374), F(Mover*, o, 0x34c), F(Mover*, o, 0x34c)->Damage(), F(Mover*, o, 0x34c)->Force(), pt, nrm, &F(Vec3f, o, 0x64), &res, col);
        if (res & 2) return;
        if (res & 1) {
            F(int, o, 0x42c) = 0;
            char* att = F(char*, o, 0x3c4);
            if (att && F(int, att, 0x5cc)) CEventDispatcher_SendTo(gEvents, 0x4f, 0, att, F(int, att, 0x5cc));
            fn_8007FA3C(o);
            return;
        }
        Record(o, pt, nrm, a);
    } else {
        F(int, o, 0x450) = 1;
        if (F(float, F(char*, o, 0x36c), 4) == 0.0f) {
            Record(o, pt, nrm, a);
            return;
        }
        Vec3f v = ((Body*)(o + 0x190))->VelocityAt(pt);
        Vec3f dv = v - Vel(o);
        float s = __builtin_fabsf((*nrm * dv).Ref().Sum());
        float max = 1.5f;
        if (s > 0.2f) {
            if (s > max) s = max;
            fn_8008462C(o, F(int, F(char*, o, 0x36c), 0x3c), s / max);
        }
        if (s < F(float, F(char*, o, 0x36c), 4)) return;
        Record(o, pt, nrm, a);
    }
}
