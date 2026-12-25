// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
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
extern TypeId lbl_803C5E5C[], lbl_803C5DFC[], lbl_803C5D1C[];
extern char lbl_803D5340[];
void fn_801CA81C(char*, int, Attach*, Object*, Object*);
int fn_800F647C(Vec3f*, float, float, F32*);
float fn_8018C24C(float, float);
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
    return fn_8018C24C(x, z);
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
            if (IsType(o, lbl_803C5E5C)) {
                if (o->kind5d4 != kind) continue;
            } else if (IsType(o, lbl_803C5DFC)) {
                if (o->kind4ec != kind) continue;
            } else if (IsType(o, lbl_803C5D1C)) {
                if (o->kind1fc != kind) continue;
            }
        }
        Vec3f at = o->pos;
        if (attach) {
            Vec3f v(0.0f, 0.0f, 0.1f);
            Vec3f from = p->Pos() + v * p->Rot();
            PORT_TEMP(Attach, a)(from);
            fn_801CA81C(lbl_803D5340, 0x60, &a, p, o);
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
        fn_800F647C(&pos, at.x, at.z, &bearing);
        bearing *= lbl_80406F88;
        float rel = WrapPi(bearing - heading);
        if (Abs(rel) >= angle) continue;
        if (IsType(o, lbl_803C5E5C)) {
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
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=2,a5=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=5,a5=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5,0x92640008=0x800,0x9261058c=0x3f800000 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0,a4=0
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0,f2=0.1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0,f3=0.1
// ppcdiff-run: PPC_POKE=a1+0x637c=0
