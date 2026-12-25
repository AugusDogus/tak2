#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Kart;
struct Tuning;
struct View;
struct M4;
struct M33;
struct Part;
struct Piece;
struct Helper;
struct M4 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Model { char p0[0xc]; GP(char) skel; };
struct Part { char p0[0xc0]; GP(Part) parent; Part* Parent() { return parent; } };
struct LevelInfo { S32 pad; S32 level; };
struct Player { char p0[0x36c]; F32 yaw; };
struct PGlobals {
    char pad[0x3a0];
    GP(LevelInfo) info;
    char pad3a4[0x3dc - 0x3a4];
    GP(Player) players[2];
    U32 count;
    char p3e8[0x26d4 - 0x3e8];
    Vec3f mid;                           // 0x26d4
    bool Has(unsigned i) { return i < count; }
    Player* Get(unsigned i) { return Has(i) ? players[i] : 0; }
    bool IsLevel(int l) { return info->level == l; }
    int Level() { return info->level; }
};
struct Game { char p0[0x118]; S32 mode; bool Is(int m) { return mode == m; } };
extern "C" {
extern GP(PGlobals) lbl_80404F64;
extern GP(Game) lbl_80404EDC;
extern Flags lbl_80405BD8, lbl_80405BDC;
extern GP(char) lbl_8040596C;
extern GP(char) lbl_80405788;
extern GP(char) lbl_80405780;
extern S32 lbl_803D525C[];
extern char lbl_803D53E4[];
void* fn_801CB364(void*, const char*, int, int);
int fn_802503A4(Kart*, void*);
int fn_8023B764(Kart*, const char*, const char*, const char*, int, int, int);
int fn_800862D4(void*, int);
int fn_80086358(void*, int);
int fn_8023B8C8(Kart*, int, int, int, int);
Vec3f fn_8023BAB8(Player*, int);
int fn_802AF10C(char* skel, GP(Part)* out, const char* name);
M4* fn_802AF104(Part*);
int fn_8020CD84(M33*, M33*);             // inverse, 0 if singular
void fn_802AF75C(Part*, Vec3f* out);
void fn_802AF730(Part*, Vec3f* out);
float fn_8018C020(float);                // asinf
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
int fn_800EC160(View*);
void fn_800E86E0(Tuning*);
void fn_800E88D0(Tuning*, const char*);
void fn_800E930C(Tuning*);
void fn_800E37E8(Kart*);
int fn_802F6EB4(char*, const char*, float);
int fn_800EA674(View*);
void fn_800EA434(View*, const char*);
void fn_800EA494(View*, const char*);
void fn_800EA584(View*, const char*);
char* fn_8025D44C(char*, const char*);
int fn_801C0BD0(const char*, Kart*, float, float, S32*);
void fn_8008BA90(const char*, GP(Piece)*);
int fn_801CE3A8(void*, const char*, int);
void fn_800E301C(Kart*);
Helper* fn_801E18B4(void* mem, const char* name, char* skel);   // constructor, 0x44 bytes
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void Set(float a, float b, float c, float d, float e, float f, float g, float h, float i)
    {
        m[0] = a; m[1] = b; m[2] = c;
        m[3] = d; m[4] = e; m[5] = f;
        m[6] = g; m[7] = h; m[8] = i;
    }
    void Set(const M4& a)
    {
        m[0] = a.m[0][0]; m[1] = a.m[0][1]; m[2] = a.m[0][2];
        m[3] = a.m[1][0]; m[4] = a.m[1][1]; m[5] = a.m[1][2];
        m[6] = a.m[2][0]; m[7] = a.m[2][1]; m[8] = a.m[2][2];
    }
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    M33& Ref() { return *this; }
    void RotateY(float a)
    {
        M33 t;
        t.Ref().SetRotY(a);
        Mul(t);
    }
    void Invert()
    {
        PORT_TEMP0(M33, inv);
        if (fn_8020CD84(this, &inv)) *this = inv;
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
static inline float Max(float a, float b) { if (a < b) a = b; return a; }
struct Tuning {
    S32 dirty;
    F32 width, front, back, bottom, top; // 0x04
    char p18[0x118 - 0x18];
    char smoke[0x28];                    // 0x118 emitter name
    F32 f140, steer, drive, f14c, f150, f154;   // 0x140
    M33 rot;                             // 0x158 inverse of the body's node
    Vec3f pos;                           // 0x17c
};
struct View {                            // one wheel
    char p0[0x34];
    F32 rest, slope, rate;               // 0x34
    char p40[0x4c - 0x40];
    Vec3f pos;                           // 0x4c
    M33 rot;                             // 0x58
    char p7c[0x9c - 0x7c];
    F32 len, force;                      // 0x9c
    char pa4[0x884 - 0xa4];
    M33 mount;                           // 0x884
    void SetPose(const Vec3f& p, const M33& r)
    {
        pos = p;
        rot = r;
        fn_800EC160(this);
    }
    // rest length, rate and slope of the load curve
    void SetSpring(float a, float b, float c) { rate = b; rest = a; slope = c; }
    void SetLoad(float t)
    {
        t = Max(t, 0.0f);
        if (t > 1.0f) t = 1.0f;
        len = t * slope + rest;
        force = rate * len;
    }
};
struct Wheel {
    GP(Part) part; View view;
    // rest length, rate and slope of the load curve
    void SetSpring(float a, float b, float c) { view.SetSpring(a, b, c); }
    void SetLoad(float t) { view.SetLoad(t); }
    void SetPose(const Vec3f& p, const M33& r) { view.SetPose(p, r); }
    void SetMount(float a, float b, float c, float d, float e, float f, float g, float h, float i) { view.mount.Set(a, b, c, d, e, f, g, h, i); }
};
struct Ends { Vec3f v[2]; };
struct Axle { F32 length; S32 f4; Wheel wheel[2]; };   // Kart + 0x5c0, two
struct Bag { S32 owner; char p4[0x1ac]; };
struct Object {
    char p0[0x30];
    VS8(a) VS8(b) VS1(c)                 // 0x30 vptr
    virtual void V17();
    VS2(d)
    virtual void V20();
};
struct Kart : Object {
    Vec3f pos;                           // 0x34
    M33 rot;                             // 0x40
    Vec3f vel, spin;                     // 0x64
    char p7c[0x80 - 0x7c];
    GP(Model) model;                     // 0x80
    char p84[0x420 - 0x84];
    S32 born;                            // 0x420
    char p424[0x42c - 0x424];
    S32 pad;                             // 0x42c
    S32 hasPad;                          // 0x430
    S32 fire;                            // 0x434
    Tuning tuning;                       // 0x438
    Axle axle[2];                        // 0x5c0
    M33 wheelRot[2];                     // 0x2880
    Vec3f startPos;                      // 0x28c8
    M33 startRot;                        // 0x28d4
    GP(Helper) helper;                   // 0x28f8
    F32 tilt, tiltSpeed, f2904;          // 0x28fc
    Bag bag;                             // 0x2908
    S32 f2ab8;
    Vec3f f2abc;
    F32 health;                          // 0x2ac8
    S32 shadow;                          // 0x2acc
    S32 f2ad0, f2ad4, f2ad8;
    U32 player;                          // 0x2adc
    F32 charge;                          // 0x2ae0
    S32 f2ae4;
    Vec3f torque;                        // 0x2ae8
    char p2af4[4];
    GP(char) sound;                      // 0x2af8
    S32 handle, f2b00;                   // 0x2afc
    S32 last[4];                         // 0x2b04
    S32 surface;                         // 0x2b14
    F32 speed;                           // 0x2b18
    Vec3f f2b1c, f2b28, f2b34;
    GP(Piece) pieces;                    // 0x2b40
    char p2b44[0x2b58 - 0x2b44];
    S32 s58, s5c, s60, s64, s68, s6c, s70;   // 0x2b58, surface ids by class
    char p2b74[0x2bc0 - 0x2b74];
    S32 boosted, f2bc4, active;          // 0x2bc0
    char p2bcc[0x2bfc - 0x2bcc];
    S32 f2bfc, f2c00, f2c04, grounded;
    void FindPieces(const char* n) { fn_8008BA90(n, &pieces); }
    bool IsPlayer(unsigned n) { return player == n; }
    bool NoPieces() { return pieces == 0; }
    bool HasPlayer() { return player <= 1; }
};
static inline Flags& ObjFlags(Kart* o) { return PORT_F(Flags, o, 0x10); }
static inline bool IsRoot(Part* p) { return p == 0; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
static inline void NormFast(Vec3f& r)
{
    float l = r.Length();
    r *= 1.0f / l;
}
static inline Vec3f SubTo(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline void SetGlow(const char* name)
{
    if (name && name[0]) fn_802F6EB4(lbl_8040596C, name, 0.5f);
}
// Sets up the catapult vehicle (o): resources and script names, the rider's inventory (rider), flags, start transform
// (given in start/yaw, taken from its player, or the origin), the four wheel nodes and the cannon helper, the inverse of
// the body node. Per axle the mount points, strut length and strut angle are averaged from the two wheel nodes and
// mirrored to both sides. Then tuning (read with prefix cfg), suspension defaults, wheel emitters, looping sound, debris
// pieces, the point between both players, surface ids, and the reset fn_800E301C.
extern "C" int fn_800E1F78(Kart* o, int unused, const char* cfg, int pad, Vec3f* start, float yaw, int rider)
{
    o->fire = 0;
    o->grounded = 0;
    o->f2bfc = 0;
    o->f2c00 = 0;
    ObjFlags(o) |= lbl_80405BDC | lbl_80405BD8;
    fn_802503A4(o, fn_801CB364(lbl_803D53E4, "replace\\catapult.dbl", 0, 0));
    fn_8023B764(o, "environ\\catapult", "catapult.mdb", "catapult.sdb", 0xffff, 0, 0xffff);
    if (rider) {
        o->bag.owner = rider;
        fn_800862D4(&o->bag, 0x3d);
        fn_800862D4(&o->bag, 0x4f);
        fn_800862D4(&o->bag, 0x50);
        if (lbl_80404F64->IsLevel(0x25)) fn_80086358(&o->bag, 0x4f);
        else fn_80086358(&o->bag, 0x3d);
    }
    fn_8023B8C8(o, 0, 1, 1, 0);
    o->f2ab8 = 1;
    o->f2ae4 = 0;
    Zero(o->f2abc);
    o->f2ad4 = 0;
    o->health = 1.0f;
    o->born = lbl_803D525C[0];
    o->pad = pad;
    o->hasPad = pad != 0;
    if (start) {
        o->pos = *start;
        o->rot.SetRotY(yaw);
    } else if (o->HasPlayer()) {
        o->pos = fn_8023BAB8(lbl_80404F64->Get(o->player), 0);
        o->rot.SetRotY(lbl_80404F64->Get(o->player)->yaw);
    } else {
        o->pos.Set(0.0f, 0.0f, 0.0f);
        o->rot.SetRotY(0.0f);
    }
    Zero(o->vel);
    Zero(o->spin);
    o->V20();
    o->V17();
    o->startPos = o->pos;
    o->startRot = o->rot;
    char* skel = o->model->skel;
    fn_802AF10C(skel, &o->axle[0].wheel[0].part, "frwhlL");
    fn_802AF10C(skel, &o->axle[0].wheel[1].part, "frwhlR");
    fn_802AF10C(skel, &o->axle[1].wheel[0].part, "bkwhlL");
    fn_802AF10C(skel, &o->axle[1].wheel[1].part, "bkwhlR");
    o->helper = fn_801E18B4(operator new(0x44), "cannon", skel);
    o->tilt = 0.0f;
    o->tiltSpeed = 1.0f;
    o->f2904 = 0.0f;
    Part* body = o->axle[0].wheel[0].part->Parent();
    if (IsRoot(body)) {
        o->tuning.rot.SetIdentity();
        Zero(o->tuning.pos);
    } else {
        o->tuning.pos = fn_802AF104(body)->Pos();
        o->tuning.rot.Set(*fn_802AF104(body));
        o->tuning.rot.Invert();
    }
    PORT_TEMP0(Ends, hub);
    float ang[2];
    PORT_TEMP0(Vec3f, d);
    M4 spare;                            // never used, only its stack slot remains
    M33 r;
    int i, j, next;
    for (i = 0; i <= 1; i++) {
        for (j = 0; j <= 1; j++) {
            fn_802AF75C(o->axle[i].wheel[j].part, &hub.v[j]);
            fn_802AF730(o->axle[i].wheel[j].part, &d);
            SubTo(d, hub.v[j]);
            NormFast(d);
            ang[j] = fn_8018C020(d.y);
        }
        hub.v[0].x = (hub.v[0].x - hub.v[1].x) * 0.5f;
        SetY(hub.v[0], (Y(hub.v[0]) + hub.v[1].y) * 0.5f);
        SetZ(hub.v[0], (Z(hub.v[0]) + hub.v[1].z) * 0.5f);
        ang[0] = (ang[0] + ang[1]) * 0.5f;
        hub.v[1].x = -hub.v[0].x;
        hub.v[1].y = Y(hub.v[0]);
        hub.v[1].z = Z(hub.v[0]);
        ang[1] = -ang[0];
        o->axle[i].length = Y(hub.v[0]) / fn_8018D25C(ang[0]);
        for (j = 0; j <= 1; j++) {
            r.SetRotZ(ang[j]);
            d.Set(0.0f, -o->axle[i].length, 0.0f);
            o->axle[i].wheel[j].SetPose(hub.v[j] + d * r, r);
            if (i == 0) o->wheelRot[j] = r;
        }
        o->axle[i].wheel[0].SetMount(0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        o->axle[i].wheel[1].SetMount(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f);
    }
    fn_800E86E0(&o->tuning);
    fn_800E88D0(&o->tuning, cfg);
    fn_800E930C(&o->tuning);
    if (lbl_80404EDC->Is(7)) {
        o->tuning.front = 1.8f;
        o->tuning.back = 1.6f;
        o->tuning.width = 2.2f;
    }
    fn_800E37E8(o);
    o->tuning.f140 = 0.0f;
    o->tuning.steer = 0.0f;
    o->tuning.drive = 0.0f;
    o->tuning.f14c = 0.0f;
    o->tuning.f150 = 0.0f;
    o->tuning.f154 = 0.0f;
    SetGlow(o->tuning.smoke);
    for (i = 0; i <= 1; i = next) {
        next = i + 1;
        for (j = 0; j <= 1; j++) {
            o->axle[i].wheel[j].SetSpring(10.0f, 1.0f, 690.0f);
            o->axle[i].wheel[j].SetLoad(0.0f);
            fn_800EA674(&o->axle[i].wheel[j].view);
            fn_800EA434(&o->axle[i].wheel[j].view, 0);
            fn_800EA494(&o->axle[i].wheel[j].view, "CatWheelDust");
            fn_800EA584(&o->axle[i].wheel[j].view, "EMITTER_WHEEL_ON_GRASS");
        }
    }
    o->f2ad0 = 0;
    Zero(o->torque);
    Zero(o->f2b1c);
    Zero(o->f2b28);
    Zero(o->f2b34);
    o->rot.RotateY(1.5f);
    o->sound = fn_8025D44C(lbl_80405788, "Sfx3D");
    fn_801C0BD0("rolling_01", o, 0.0f, 0.0f, &o->handle);
    o->f2b00 = 0;
    o->surface = -1;
    for (i = 0; i < 4; i++) o->last[i] = -1;
    o->FindPieces("catapult_piece");
    if (o->NoPieces()) o->FindPieces("catbreak");
    if (o->IsPlayer(1)) {
        Vec3f a = fn_8023BAB8(lbl_80404F64->Get(0), 0);
        Vec3f b = fn_8023BAB8(lbl_80404F64->Get(1), 0);
        Vec3f d = a - b;
        d *= 0.5f;
        d += b;
        lbl_80404F64->mid = d;
    }
    o->s58 = fn_801CE3A8(lbl_80405780, "Dirt", -1);
    o->s5c = fn_801CE3A8(lbl_80405780, "Stone", -1);
    o->s60 = fn_801CE3A8(lbl_80405780, "Wood", -1);
    o->s64 = fn_801CE3A8(lbl_80405780, "Grass", -1);
    o->s68 = fn_801CE3A8(lbl_80405780, "Bounce", -1);
    o->s70 = fn_801CE3A8(lbl_80405780, "Ice", -1);
    o->s6c = fn_801CE3A8(lbl_80405780, "Snow", -1);
    o->active = 0;
    o->boosted = 0;
    o->f2bc4 = 1;
    fn_800E301C(o);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=0,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=0,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
