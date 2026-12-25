#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct State { char pad[4]; U32 flags4; U32 flags8; };
struct Object {
    U32 type;
    U32 Type() const { return type; }
    char p4[0x30];
    Vec3f pos;                 // 0x34
    Mtx33 rot;                 // 0x40
    char p64[0xa8];
    U32 f10c;
    char p110[0xec];
    S32 kind1fc;
    char p200[0x16c];
    F32 heading;               // 0x36c
    char p370[0x17c];
    S32 kind4ec; char p4f0[4]; GP(State) state4f4;
    char p4f8[0x94]; F32 f58c; char p590[0x44];
    S32 kind5d4; char p5d8[4]; GP(State) state5dc;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    Vec3f Fwd() const { const Mtx33& r = rot; return Vec3f(r.m[6], r.m[7], r.m[8]); }
};
static inline bool IsType(const Object* o, const TypeId* t) { return (o->Type() & t->mask) == t->value; }
struct ObjList { GP(GP(Object)) data; GP(Object)& operator[](int i) { return data[i]; } };
struct Player : Object {
    char p5e0[0x5d98];
    ObjList objs; S32 count;      // 0x6378
    char p6380[0x138];
    F32 bestBearing; Vec3f bestPos;      // 0x64b8
};
// Attach point query: the start position in, the offset in the target's space out.
struct Attach {
    F32 x, y, z, ox, oy, oz;
    Attach(const Vec3f& p) { x = p.x; y = p.y; z = p.z; ox = 0.0f; oy = 0.0f; oz = 0.0f; }
    Vec3f Offset() const { return Vec3f(ox, oy, oz); }
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees to radians
extern TypeId kClass_Pickup[], lbl_803C5DFC[], kClass_Simple[];
extern char gEvents[];
void CEventDispatcher_SendTo(char*, int, Attach*, Object*, Object*);
int Camera__TryComputeHeadingBetweenXZPoints(Vec3f*, float, float, F32*);
float atan2f(float, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float LenSqXZ(const Vec3f& v) { return v.x * v.x + v.z * v.z; }
static inline float AbsY(const Vec3f& v) { return fabsf(v.y); }
static inline float Abs(float x) { return fabsf(x); }
// Pick the best target among the player's listed objects of the given type (and kind, when kind >= 0): within range on the ground
// plane, height vertically and angle of the heading. The score is twice the squared distance plus the angle; the winner goes to
// *out, its bearing (or, for an object with flag 2, the way it faces) and position to the player. With attach set the object's
// attach point (message 0x60) is used instead of its origin. Returns whether anything was found.
extern "C" int fn_801169A4(Player* p, const TypeId* type, int kind, GP(Object)* out, float range, float angle, int attach, float height)
{
    int n = p->count;
    if (n == 0) return 0;
    Vec3f d;
    float range2 = range * range;
    int found = 0;
    float best = 3.39e38f;
    PORT_TEMP(Vec3f, pos)(p->pos);
    for (int i = 0; i < n; i++) {
        Object* o = p->objs[i];
        if (!IsType(o, type)) continue;
        if (kind >= 0) {
            if (IsType(o, kClass_Pickup)) {
                if (o->kind5d4 != kind) continue;
            } else if (IsType(o, lbl_803C5DFC)) {
                if (o->kind4ec != kind) continue;
            } else if (IsType(o, kClass_Simple)) {
                if (o->kind1fc != kind) continue;
            }
        }
        Vec3f at = o->pos;
        if (attach) {
            Vec3f v(0.0f, 0.0f, 0.1f);
            Vec3f from = p->Pos() + v * p->Rot();
            PORT_TEMP(Attach, a)(from);
            CEventDispatcher_SendTo(gEvents, 0x60, &a, p, o);
            Vec3f off = a.Offset();
            Vec3f w = off * o->Rot();
            at += w;
        }
        float heading = WrapPi(p->heading);
        d = pos - at;
        float dist = LenSqXZ(d);
        if (AbsY(d) >= height) continue;
        if (dist >= range2) continue;
        PORT_TEMP0(F32, bearing);
        Camera__TryComputeHeadingBetweenXZPoints(&pos, at.x, at.z, &bearing);
        bearing *= lbl_80406F88;
        float rel = WrapPi(bearing - heading);
        if (Abs(rel) >= angle) continue;
        if (IsType(o, kClass_Pickup)) {
            if ((o->state5dc->flags8 & 0x800) && o->f58c > 0.0f) continue;
            o->f10c |= 0x10000;
        }
        float score = dist * 2.0f + Abs(rel);
        if (found && score >= best) continue;
        best = score;
        found = 1;
        if (out) *out = o;
        if (IsType(o, lbl_803C5DFC) && (o->state4f4->flags4 & 2)) {
            Vec3f f;
            f = o->Fwd();
            p->bestBearing = WrapPi(Atan2(-f.x, -f.z));
        } else {
            p->bestBearing = bearing;
        }
        p->bestPos = at;
    }
    return found;
}
