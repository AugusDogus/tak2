#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Path;
// Path mover at +0x40c (vptr at +0xa0): slot 12 = SetPath, slot 13 = SetT
struct Mover { char pad[0xa0]; VS8(a) VS3(b) virtual void SetPath(Path*); virtual void SetT(float); };
struct Body { char pad[0x30]; VS8(a) VS3(b) virtual void Show(int); };     // creature body, slot 12
struct Creature {
    char p0[0x34];
    Vec3f pos;                                // +0x34
    char p40[0x24]; Vec3f vel;                // +0x64
    char p70[0x838 - 0x70]; F32 range;
    char p83c[0x868 - 0x83c]; S32 f868; S32 f86c; S32 f870;
    char p874[0x8a8 - 0x874]; char pathName[0x60];
    GP(Creature) target;                      // +0x908
    char p90c[0xc]; F32 dist;
    char p91c[0x92c - 0x91c]; S32 nextState; char p930[4]; S32 phase;
    char p938[0x94c - 0x938]; GP(Creature) rider;
    char p950[4]; Vec3f center; S32 busy; F32 busyStart; F32 timeout;
    char p96c[0xc]; Vec3f aim; F32 aimYaw;
    char p988[0xa20 - 0x988]; S32 moveOn; S32 fa24;
    char pa28[0xa84 - 0xa28]; Vec3f home;
};
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
extern "C" {
extern Clock gTime;               // game time at +0x20
extern S32 lbl_80405F88;                 // random number state
float RandRange(S32*, float, float);
int fn_800BA260(Creature*);
void CActor_MarkForDeath(Creature*, float);
int CActor_StartAnimation(Creature*, int, int, int, int);
void* GetPathMgr();
Path* PathManager__FindPath(void*, const char*, int);
void fn_800B6808(Creature*, int);
void CEnemy_TurnToward(Creature*, Vec3f);
void CEnemy_SetState(Creature*, int);
int fn_800D3908(Creature*);
int fn_800D3714(Creature*);
void fn_80205B5C(Creature*, float, float, float);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Ref().Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
// Hover/wander state machine (p+0x934: 0 start, 1 wander, 3 wait, 5 leave).
extern "C" void fn_800BA2A8(Creature* p)
{
    Vec3f d;
    if (p->busy != 0) return;
    switch (p->phase) {
    case 0:
        if (!fn_800BA260(p) && p->nextState == 0) CActor_MarkForDeath(p, 0.0f);
        CActor_StartAnimation(p, 0x100, 0, 0, 0);
        if (p->f868 != 0 && p->nextState != 0x15) {
            p->moveOn = 0;
            p->fa24 = 0;
            Path* path = PathManager__FindPath(GetPathMgr(), p->pathName, -1);
            if (path != 0) {
                ((Mover*)((char*)p + 0x40c))->SetPath(path);
                ((Mover*)((char*)p + 0x40c))->SetT(0.0f);
                ((Body*)p)->Show(1);
                fn_800B6808(p, 3);
                return;
            }
        }
        ((Body*)p)->Show(0);
        fn_800B6808(p, 1);
        p->center = p->pos;
        if (p->nextState == 0x15) p->center = p->pos;
        else p->center = p->home;
        CEnemy_TurnToward(p, p->center);
        p->timeout = gTime.time + 5.0f;
        break;
    case 3:
        if (!fn_800D3908(p) || p->f870 != 0) CEnemy_SetState(p, 0x15);
        break;
    case 1: {
        const Vec3f& pos = p->pos;
        if (!(LenSq(pos - p->aim) >= 1.5f)) {
            d.Set(0.0f, 0.0f, 0.0f);
            d.x = RandRange(&lbl_80405F88, -1.5f, 1.5f);
            SetY(d, RandRange(&lbl_80405F88, -1.5f, 1.5f));
            SetZ(d, RandRange(&lbl_80405F88, -1.5f, 1.5f));
            d = d + p->center;
            CEnemy_TurnToward(p, d);
        } else {
            d = p->aim - pos;
            Normalize(d);
            p->vel = d;
            fn_80205B5C(p, p->aimYaw, 1.0f, 0.0f);
        }
        if (p->f870 != 0) {
            if (!(p->dist >= p->range)) {
                p->rider = p->target;
                fn_800B6808(p, 5);
            }
        } else if (!(gTime.time <= p->timeout)) {
            p->timeout = gTime.time + 5.0f;
            if (fn_800D3714(p)) fn_800B6808(p, 5);
        }
        break;
    }
    case 5:
        CEnemy_SetState(p, 7);
        break;
    }
}
