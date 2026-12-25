// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_VZERO=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0xbf000000 PPC_VZERO=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0xbf000000 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f733333 PPC_VZERO=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f733333 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_VZERO=1 PPC_ARGS=a2=0x91010100 PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0,a1+0x174=0x91010100
// ppcdiff-run: PPC_POKE=0x803C5E5C=1,0x803C5E60=0,0x803C5D3C=1,0x803C5D40=0 PPC_RET=fn_802C1648=1 PPC_AFTER=fn_802C1648:a3+4=0x3f000000 PPC_VZERO=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct Probe { char pad[0x4]; VS1(p) virtual void Test(S32* out); };
struct Body {
    char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char p70[0x36c - 0x70]; F32 yaw; char p370[4]; Vec3f anchor; char p380[0x60];
    GP(Probe) probe; char p3e4[0x115c - 0x3e4]; char machine[4];
    const Vec3f& Pos() const { return pos; } const Mtx33& Rot() const { return rot; }
};
struct Sub { char p0[0x2824]; S32 blocked; };
struct Grab { GP(Body) body; char p4[0xec]; GP(Sub) sub; char pf4[0x15c - 0xf4]; Vec3f contact; char p168[0xc]; GP(U32) owner; };
extern "C" {
extern TypeId lbl_803C5E5C[], lbl_803C5D3C[];
extern const F32 lbl_80406F68;            // pi
float fn_8018C24C(float, float);          // atan2f
float fn_8018D424(float);                 // sinf
float fn_8018D25C(float);                 // cosf
int fn_802C1648(char*, Vec3f*, Vec3f*);   // contact point and normal
void fn_80130734(Sub*);
void fn_80130B38(Sub*);
int fn_80146D00(char*, int);
void fn_8011512C(Body*, const char*, float, int);
int fn_801187FC(Body*, int, int, int, int, int);
void fn_80137EC0(Sub*, U32*, char*);
}
static inline bool IsType(const U32* o, const TypeId* t) { return (*o & t->mask) == t->value; }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Wall contact while swinging: on a steep enough wall the body is turned to face away, moved off the wall by 0.01 and
// the action is started; a contact with the held object itself reverses the swing. fn_80137EC0 always follows.
extern "C" void fn_80109928(Grab* g, U32* o, char* c)
{
    if (!IsType(o, lbl_803C5E5C) && !IsType(o, lbl_803C5D3C)) {
        PORT_TEMP0(Vec3f, at);
        PORT_TEMP0(Vec3f, n);
        int hit = 0;
        if (fn_802C1648(c, &at, &n)) hit = n.y > -0.9f;
        if (hit) {
            if (!(n.y >= 0.9f)) {
Vec3f d = g->contact - g->body->anchor;
SetY(d, 0.0f);
                if (Normalize(d)) {
                    Vec3f w = n;
                    SetY(w, 0.0f);
                    NormFast(w);
                    hit = Dot(d, w) < -0.5f;
                }
            }
            if (hit) {
                PORT_TEMP0(S32, busy);
                g->body->probe->Test(&busy);
                if (busy) {
                    fn_80130734(g->sub);
                } else if (g->owner == o) {
                    fn_80146D00(g->body->machine, 0x13);
                    NormFast(g->body->vel);
                    g->body->vel *= -1.0f;
                    g->body->vel.y = 2.0f;
                } else {
                    fn_80130B38(g->sub);
                    if (!g->sub->blocked && !(n.y >= 0.9f)) {
                        Vec3f loc = MulCol(g->body->rot, at - g->body->pos);
                        g->body->yaw = Atan2(-n.x, -n.z);
                        SetRotY(g->body->rot, g->body->yaw);
                        g->body->pos = at - loc * g->body->rot;
                        g->body->pos += n * 0.01f;
                        fn_8011512C(g->body, "sinWallAngle", __builtin_fabsf(n.y), 0);
                        fn_801187FC(g->body, 0x1c00, 1, 0, 0, 1);
                    }
                }
            }
        }
    }
    fn_80137EC0(g->sub, o, c);
}
