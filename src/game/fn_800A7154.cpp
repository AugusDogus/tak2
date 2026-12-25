#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M33 : Mtx33 {
    M33() {}
    M33(const M33& b) { *(Mtx33*)this = b; }
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
};
struct Mask { S32 bits; };
// Tuning values of a trampoline (registry entry "trampoline_context")
struct Cfg {
    F32 emptyMass, riderMass, rest, fc, omega, f14, decay, f1c, grow, asymptoteSpeed, maxSpeed;
};
// Where a trampoline throws its riders (registry entry "target_context")
struct Target {
    S32 on;
    Vec3f pos;
    F32 height, xzVel, miss;
};
struct ParamSet {
    char p0[0x18];
    GP(void) vt;
    char p1c[8];
};
struct Mtx44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Instance { char p0[0x10]; Mtx44 mtx; };
struct Color { U8 r, g, b, a; };
struct Rider { S32 obj; F32 mass; };
struct Riders { Rider r[3]; };
struct Box { Vec3f lo, hi; };
struct Hull {
    S32 kind;
    Box box;
    F32 radius;
    GP(M33) rot;
    const M33& Rot() const { return *rot; }
    void SetRadius() { radius = box.hi.Length(); }
};
struct SprungBase { char p0[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS1(g) virtual void Reset(int); };
struct Sprung : SprungBase {             // spring-mounted platform
    Vec3f pos;
    M33 rot;
    Vec3f vel, spin;
    char p7c[0xa4 - 0x7c];
    GP(char) fa4;
    char pa8[0x128 - 0xa8];
    S32 f128;
    char p12c[8];
    S32 flags;
    Hull hull;
    char p15c[0x200 - 0x15c];
    S32 surface;
    char p204[0x27c - 0x204];
    Vec3f center, centerOff;
    char p294[0x40c - 0x294];
    GP(Cfg) cfg;
    GP(Target) target;
    S32 moving;
    Vec3f axis, anchor;
    M33 frame;
    S32 empty;
    F32 mass, f45c;
    F32 ext, extVel, extAcc;             // spring extension along the axis
    Vec3f worldAnchor;
    M33 worldFrame;
    Vec3f worldVel;
    S32 mode;
    F32 reach2, v0, t0, a0, b0;
    Riders was, riders;
    S32 changed;
    Flags& ObjFlags() { return *(Flags*)&p0[0x14]; }
};
extern "C" {
extern GP(char) gTuning;            // parameter database
extern GP(char) gSurfaces;            // surface table
extern char lbl_80366660[], lbl_80366690[];   // vtables of the two parameter sets
extern char gDataPath[];              // world (points and instances)
extern char gAttrReader[];              // level settings
extern Flags kLayer20000000, lbl_80405BDC;
extern Mask kLayerAll;
extern const Mask lbl_80407070, lbl_80407074;
extern F32 lbl_80406F6C;                 // 2 pi
int fn_80202138(Sprung*);
int CSurfaceTable_FindType(char*, const char*, int);      // surface id by name
void fn_801E1DFC(void*);
void AttribReader_BeginSection(void*, const char*);
char* Attr_ReadString(void*, const char*, const char*);    // setting string
float Attr_ReadFloat(void*, const char*, const char*);    // setting float
int Attr_ReadInt(void*, const char*, const char*);      // setting int
int strcmp(const char*, const char*);   // stricmp
int strcasecmp(const char*, const char*);   // strcmp
ParamSet* TuningTable__FindByName(char*, const char*, int);   // find
int fn_801CDA94(void*);                          // base constructor
void TuningTable__Load(void*, const char*, const char*);
void fn_801CDA84(char*, void*);                   // add
Vec3f* NamedPoint__FindByName(char*, const char*, int);
Instance* fn_801CBA50(char*, const char*, int, int);
void fn_80280674(char*, int);
void fn_800A83B0(Sprung*);
}
struct CfgSet : ParamSet {
    Cfg v;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    CfgSet() { fn_801CDA94(this); vt = lbl_80366690; }
};
struct TargetSet : ParamSet {
    Target v;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    TargetSet() { fn_801CDA94(this); vt = lbl_80366660; }
};
static inline CfgSet* FindCfg(char* db, const char* name, const char* type)
{
    CfgSet* s = (CfgSet*)TuningTable__FindByName(db, name, 0x2c);
    if (!s) {
        s = new CfgSet;
        TuningTable__Load(s, name, type);
        fn_801CDA84(db, s);
    }
    return s;
}
static inline TargetSet* FindTarget(char* db, const char* name, const char* type)
{
    TargetSet* s = (TargetSet*)TuningTable__FindByName(db, name, 0x1c);
    if (!s) {
        s = new TargetSet;
        TuningTable__Load(s, name, type);
        fn_801CDA84(db, s);
    }
    return s;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// a times the transpose of b
static inline M33 MulT(const Mtx33& a, const Mtx33& b) {
    M33 t;
    {
        float x = a.m[0], y = a.m[1], z = a.m[2];
        t.m[0] = x * b.m[0] + y * b.m[1] + z * b.m[2];
        t.m[1] = x * b.m[3] + y * b.m[4] + z * b.m[5];
        t.m[2] = x * b.m[6] + y * b.m[7] + z * b.m[8];
    }
    {
        float x = a.m[3], y = a.m[4], z = a.m[5];
        t.m[3] = x * b.m[0] + y * b.m[1] + z * b.m[2];
        t.m[4] = x * b.m[3] + y * b.m[4] + z * b.m[5];
        t.m[5] = x * b.m[6] + y * b.m[7] + z * b.m[8];
    }
    {
        float x = a.m[6], y = a.m[7], z = a.m[8];
        t.m[6] = x * b.m[0] + y * b.m[1] + z * b.m[2];
        t.m[7] = x * b.m[3] + y * b.m[4] + z * b.m[5];
        t.m[8] = x * b.m[6] + y * b.m[7] + z * b.m[8];
    }
    return t;
}
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline int IsTrue(const char* s) { int r = 0; if (s) r = strcmp(s, "True") == 0; return r; }
static inline bool Missing(float v) { return v == 3.39e38f; }
// a level setting under two names; a missing one leaves the old value
#define READ(key, alt, expr) { float v = Attr_ReadFloat(gAttrReader, key, alt); if (!Missing(v)) expr; }

// Trampoline setup: clears the spring state, reads the spring axis, the tuning values and the target from the level
// settings ("trampoline_info"; a named registry entry when tuned in the game), widens a flat collision box to at
// least 0.1 per half axis and refreshes the sprung mass. Returns 0 when the base setup fails.
extern "C" int fn_800A7154(Sprung* o)
{
    o->moving = 0;
    if (!fn_80202138(o)) return 0;
    o->flags = kLayerAll.bits;
    Zero(o->vel);
    Zero(o->spin);
    o->surface = CSurfaceTable_FindType(gSurfaces, "trampoline", -1);
    o->f128 = lbl_80407070.bits | lbl_80407074.bits;
    o->ObjFlags() = lbl_80405BDC | kLayer20000000;
    Zero(o->anchor);
    o->frame.SetIdentity();
    for (int i = 0; i < 3; i++) {
        o->was.r[i].obj = 0;
        o->riders.r[i].obj = 0;
    }
    o->Reset(0);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "trampoline_info");
    char* mp = Attr_ReadString(gAttrReader, "trampoline_moving_platform", "moving_platform");
    o->moving = IsTrue(mp);
    o->axis.x = Attr_ReadFloat(gAttrReader, "trampoline_x_axis", "x_axis");
    SetY(o->axis, Attr_ReadFloat(gAttrReader, "trampoline_y_axis", "y_axis"));
    SetZ(o->axis, Attr_ReadFloat(gAttrReader, "trampoline_z_axis", "z_axis"));
    if (o->axis.x == 3.39e38f || Y(o->axis) == 3.39e38f || Z(o->axis) == 3.39e38f) o->axis.Set(0.0f, 1.0f, 0.0f);
    o->axis = MulCol(o->rot, o->axis);

    int done = 0;
    char* s = Attr_ReadString(gAttrReader, "trampoline_tune_in_game", "tune_in_game");
    if (s && strcmp(s, "True") == 0) {
        char* name = Attr_ReadString(gAttrReader, "trampoline_context", "context");
        if (name) {
            o->cfg = &FindCfg(gTuning, name, "var")->v;
            done = 1;
        }
    }
    if (!done) {
        o->cfg = &FindCfg(gTuning, 0, 0)->v;
        READ("trampoline_empty_mass", "empty_mass", o->cfg->emptyMass = v)
        READ("trampoline_default_rider_mass", "default_rider_mass", o->cfg->riderMass = v)
        READ("trampoline_rest_position", "rest_position", o->cfg->rest = v)
        READ("trampoline_frequency", "frequency", o->cfg->omega = v * lbl_80406F6C)
        READ("trampoline_decay_time_constant", "decay_time_constant", o->cfg->decay = 1.0f / v)
        READ("trampoline_grow_time_constant", "grow_time_constant", o->cfg->grow = 1.0f / v)
        READ("trampoline_asymptote_speed", "asymptote_speed", o->cfg->asymptoteSpeed = v)
        READ("trampoline_max_speed", "max_speed", o->cfg->maxSpeed = v)
    }

    done = 0;
    char* kind = Attr_ReadString(gAttrReader, "tramp_target", "tramp_target");
    if (kind && strcmp(kind, "target_tune_in_game") == 0) {
        char* name = Attr_ReadString(gAttrReader, "target_context", "target_context");
        if (name) {
            o->target = &FindTarget(gTuning, name, "var")->v;
            done = 1;
        }
    }
    if (!done) {
        o->target = &FindTarget(gTuning, 0, 0)->v;
        o->target->on = 0;
        if (kind && strcmp(kind, "Named") == 0) {
            char* type = Attr_ReadString(gAttrReader, "tramp_target_type", "tramp_target_type");
            char* name = Attr_ReadString(gAttrReader, "tramp_target_name", "tramp_target_name");
            if (type && *type && name && *name) {
                if (strcasecmp(type, "point") == 0) {
                    Vec3f* p = NamedPoint__FindByName(gDataPath, name, 0);
                    if (p) {
                        o->target->pos = *p;
                        o->target->on = 1;
                    }
                } else if (strcasecmp(type, "instance") == 0) {
                    Instance* p = fn_801CBA50(gDataPath, name, 0, 0);
                    if (p) {
                        o->target->pos = p->mtx.Pos();
                        o->target->on = 1;
                    }
                }
                READ("target_height", "target_height", o->target->height = v)
                READ("target_xzVel", "target_xzVel", o->target->xzVel = v)
                READ("target_miss", "target_miss", o->target->miss = v)
            }
        }
    }

    s = Attr_ReadString(gAttrReader, "trampoline_diffuse_color", "diffuse_color");
    if (s && strcmp(s, "True") == 0) {
        Color c;
        c.r = Attr_ReadInt(gAttrReader, "trampoline_diffuse_red", "diffuse_red");
        c.g = Attr_ReadInt(gAttrReader, "trampoline_diffuse_green", "diffuse_green");
        c.b = Attr_ReadInt(gAttrReader, "trampoline_diffuse_blue", "diffuse_blue");
        c.a = Attr_ReadInt(gAttrReader, "trampoline_diffuse_alpha", "diffuse_alpha");
        if (o->fa4) fn_80280674(o->fa4, PORT_F(S32, &c, 0));   // the four bytes as one big-endian word
    }

    o->ext = 0.0f;
    o->extVel = 0.0f;
    o->f45c = 0.0f;
    o->extAcc = 0.0f;
    o->worldAnchor = o->pos;
    o->worldFrame = o->rot;
    Zero(o->worldVel);
    o->changed = 0;

    M33 local = MulT(o->rot, o->hull.Rot());
    Vec3f a = o->axis * local;
    Vec3f d(0.0f, 0.0f, 0.0f);
    Box& box = o->hull.box;
    if (!(o->hull.box.hi.x >= 0.1f)) {
        d.x = !(a.x < 0.0f) ? o->hull.box.hi.x - 0.1f : 0.1f - o->hull.box.hi.x;
        box.hi.x = 0.1f;
    }
    if (!(Y(box.hi) >= 0.1f)) {
        d.y = !(Y(a) < 0.0f) ? Y(box.hi) - 0.1f : 0.1f - Y(box.hi);
        SetY(box.hi, 0.1f);
    }
    if (!(Z(box.hi) >= 0.1f)) {
        d.z = !(Z(a) < 0.0f) ? Z(box.hi) - 0.1f : 0.1f - Z(box.hi);
        SetZ(box.hi, 0.1f);
    }
    o->centerOff += MulCol(local, d);
    box.lo = Neg(box.hi);
    o->hull.SetRadius();
    fn_800A83B0(o);
    return 1;
}
