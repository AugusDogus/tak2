#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Strip;
struct Actor {
    U32 type; char p4[0x30]; Vec3f pos; char p40[0x6704]; GP(Actor) target; GP(Strip) strip;
    bool Is(const TypeId& t) const { return (type & t.mask) == t.value; }
};
struct Camera { char p0[0x2c4]; Vec3f pos; };
extern "C" {
extern TypeId kClass_Fighter[];            // type id
int fn_802A4D54(Strip*);                 // strip alive
int CActor_GetBoneMatrix(Actor*, const char*, U8*);   // find a bone
Vec3f fn_8023BF5C(Actor*, int);          // bone position
Camera* SceneMgr__FindSceneByType(int);                // camera
void fn_802A4E48(Strip*, int, Vec3f*, Vec3f*);   // strip edge
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Tether ribbon between the player's right hand and the held target (p+0x6744, raised 0.8 for one object type):
// a camera-facing strip (p+0x6748) 0.04 wide, one edge at each end.
extern "C" void fn_80119034(Actor* p)
{
    Actor* tgt = p->target;
    if (!p->strip || !tgt || !fn_802A4D54(p->strip)) return;
    Vec3f hand, end;
    PORT_TEMP0(U8, bone);
    CActor_GetBoneMatrix(p, "handright", &bone);
    hand = fn_8023BF5C(p, bone);
    end = tgt->pos;
    if (tgt->Is(kClass_Fighter[0])) end.y += 0.8f;
    Vec3f d = hand - end;
    Vec3f e = SceneMgr__FindSceneByType(0)->pos - hand;
    Vec3f n = Cross(d, e);
    n.Normalize();
    n *= 0.02f;
    PORT_TEMP0(Vec3f, a);
    PORT_TEMP0(Vec3f, b);
    a = hand + n;
    b = hand - n;
    fn_802A4E48(p->strip, 0, &a, &b);
    a = end + n;
    b = end - n;
    fn_802A4E48(p->strip, 1, &a, &b);
}
