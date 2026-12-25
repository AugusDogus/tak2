// ppcdiff-run: PPC_RET=fn_80202138=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_8018D424(float);   // sinf
extern "C" float fn_8018D25C(float);   // cosf
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity() { m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f; }
    void SetRotX(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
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
};
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
    Flags operator~() const { Flags r(~v); return r; }
    void operator|=(const Flags& o) { v |= o.v; }
    void operator&=(const Flags& o) { v &= o.v; }
};
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
extern "C" const F32 lbl_80406F68;       // pi
extern "C" float fn_8018C24C(float, float);        // atan2f
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Mtx44 { F32 m[16]; Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); } };
struct Inst { char p0[0x10]; Mtx44 mtx; };
struct Node;
struct Model { char p0[0xc]; GP(Node) node; char p10[0x50 - 0x10]; Vec3f center; F32 radius; Vec3f lo, hi; };
struct Shape { S32 kind; Vec3f lo, hi; F32 radius; GP(M33) rot; GP(Vec3f) pos; };
struct Chain {
    char p0[0x38];
    F32 sag;                 // +0x38
    F32 sagStart, sagEnd;    // +0x3c, +0x40
    F32 f44;
    F32 tautness, damping;   // +0x48, +0x4c
    F32 width;               // +0x50
    char p54[0x90 - 0x54];
    Vec3f a, b;              // +0x90, +0x9c ends
    F32 len;                 // +0xa8
    F32 yaw;                 // +0xac
    char pb0[0xbc - 0xb0];
    F32 mark;                // +0xbc place of the transfer point, 0..1
    char pc0[0xd0 - 0xc0];
    void SetSag(float v) { sag = v * 1.2f; }
    void SetSagStart(float v) { sagStart = v; }
    void SetSagEnd(float v) { sagEnd = v; }
    void SetTautness(float v) { tautness = v; }
    void SetDamping(float v) { damping = v; }
    void SetWidth(float v) { width = v * 0.5f; }
    void SetMark(float v) { mark = v * 0.01f; }
    float Sag() const { return sag; }
    float Width() const { return width; }
    float Yaw() const { return yaw; }
    const Vec3f& A() const { return a; }
    const Vec3f& B() const { return b; }
};
struct ZipLine {
    char p0[0x10];
    Flags flags;
    char p14[0x34 - 0x14];
    Vec3f pos;               // +0x34
    M33 mtx;                 // +0x40
    Vec3f vel, spin;         // +0x64, +0x70
    char p7c[0x80 - 0x7c];
    GP(Model) model;         // +0x80
    char p84[0x138 - 0x84];
    Shape shape;             // +0x138
    char p160[0x24c - 0x160];
    S32 f24c, f250;
    char p254[0x264 - 0x254];
    S32 info;                // +0x264 has a zipline_info section
    char p268[0x27c - 0x268];
    Vec3f center;            // +0x27c
    char p288[0x40c - 0x288];
    S32 pitch;               // +0x40c sound pitch
    Chain chain;             // +0x410
    M33 rot;                 // +0x4e0
    U32 level : 1, rest : 31;   // +0x504
};
extern "C" {
extern const Flags lbl_80405BD8, lbl_80405C00, lbl_80405BE8;
extern char lbl_803D55F4[];              // settings reader
extern char lbl_803D53E4[];              // level registry
extern char* lbl_803A1390[];             // pitch names
int fn_80202138(ZipLine*);
void fn_8020B34C(ZipLine*);
int fn_800AEC94(Chain*, Model*, const char*, char*);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);        // string setting
float fn_801E1E30(char*, const char*, const char*);        // float setting
int fn_80190D44(const char*, const char*);                 // stricmp
int fn_80190C20(const char*, const char*);                 // strcmp
Vec3f* fn_801CC020(char*, const char*, int);               // find a named point
Inst* fn_801CBA50(char*, const char*, int, int);           // find a named instance
void fn_800AEEE8(Chain*, Vec3f*, Vec3f*);
void fn_8023F858(Chain*);
void fn_802ADA04(Node*);
int fn_80207D58(ZipLine*, const char*, int);
void fn_80252418(ZipLine*);
}
#define READ(name, key, expr) { float v = fn_801E1E30(lbl_803D55F4, name, key); if (v != 3.39e38f) expr; }
// Set up a zip line: read the tuning of its rope, hang the rope between the object and the attach point (a named point
// or instance), and build the oriented collision box and the bounds of the model from the two ends.
extern "C" int fn_800AD794(ZipLine* s)
{
    if (!fn_80202138(s)) return 0;
    s->flags |= lbl_80405BD8 | lbl_80405C00;
    s->flags |= lbl_80405BE8;
    if (s->f24c == 0) {
        s->f250 = 1;
        fn_8020B34C(s);
    }
    s->vel.Set(0.0f, 0.0f, 0.0f);
    s->spin.Set(0.0f, 0.0f, 0.0f);
    s->pitch = -1;
    fn_800AEC94(&s->chain, s->model, "Rope", 0);
    if (s->info) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, "zipline_info");
        READ("zipline_max_sag", "max_sag", s->chain.SetSag(v))
        READ("zipline_max_sag_start", "max_sag_start", s->chain.SetSagStart(v))
        READ("zipline_max_sag_end", "max_sag_end", s->chain.SetSagEnd(v))
        READ("zipline_tautness", "tautness", s->chain.SetTautness(v))
        READ("zipline_damping", "damping", s->chain.SetDamping(v))
        READ("zipline_obb_width", "obb_width", s->chain.SetWidth(v))
        READ("zipline_transfer_point", "transfer_point", s->chain.SetMark(v))
        char* name = fn_801E1E58(lbl_803D55F4, "zipline_pitch", "pitch");
        if (name) {
            int i = 0;
            while (lbl_803A1390[i][0] && fn_80190D44(name, lbl_803A1390[i])) i++;
            if (i == 0) s->pitch = -1;
        }
    }
    Vec3f to;
    to.Set(3.39e38f, 3.39e38f, 3.39e38f);
    if (s->info) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, "zipline_info");
        char* type = fn_801E1E58(lbl_803D55F4, "zipline_attach_type", "attach_type");
        char* name = fn_801E1E58(lbl_803D55F4, "zipline_attach_name", "attach_name");
        if (type && *type && name && *name) {
            if (fn_80190C20(type, "point") == 0) {
                Vec3f* p = fn_801CC020(lbl_803D53E4, name, 0);
                if (p) to = *p;
            } else if (fn_80190C20(type, "instance") == 0) {
                Inst* p = fn_801CBA50(lbl_803D53E4, name, 0, 0);
                if (p) to = p->mtx.Pos();
            }
        }
    }
    fn_800AEEE8(&s->chain, &s->pos, &to);
    fn_8023F858(&s->chain);
    fn_802ADA04(s->model->node);
    s->level = __builtin_fabsf(s->chain.A().y - s->chain.B().y) < 0.1f;
    s->mtx.SetIdentity();
    Shape* h = &s->shape;
    h->rot = &s->rot;
    h->pos = &s->center;
    s->rot.SetRotX(Atan2(s->chain.B().y - s->chain.A().y, -LenXZ(s->chain.B() - s->chain.A())));
    {
        M33 t;
        M33& r = t;
        r.SetRotY(s->chain.Yaw());
        s->rot.Mul(r);
    }
    s->center = (s->chain.B() + s->chain.A()) * 0.5f;
    Vec3f& lo = s->shape.lo;
    Vec3f& hi = s->shape.hi;
    hi.z = (s->chain.B() - s->chain.A()).Length() * 0.5f;
    hi.x = s->chain.Width();
    hi.y = s->chain.Width();
    lo = Neg(hi);
    h->radius = hi.Length();
    s->model->center = (s->chain.B() + s->chain.A()) * 0.5f;
    s->model->radius = (s->chain.B() - s->chain.A()).Length() * 0.5f;
    s->model->lo.Set(Min(s->chain.A().x, s->chain.B().x) - s->chain.Sag(), Min(s->chain.A().y, s->chain.B().y) - s->chain.Sag(), Min(s->chain.A().z, s->chain.B().z) - s->chain.Sag());
    s->model->hi.Set(Max(s->chain.A().x, s->chain.B().x) + s->chain.Sag(), Max(s->chain.A().y, s->chain.B().y) + s->chain.Sag(), Max(s->chain.A().z, s->chain.B().z) + s->chain.Sag());
    fn_80207D58(s, "rope", 0);
    fn_80252418(s);
    return 1;
}
