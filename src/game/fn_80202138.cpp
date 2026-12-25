#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a);
    void SetRotY(float a);
    void SetRotZ(float a);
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
    void RotateY(float a);
    void RotateZ(float a);
};
// Diagonal scale matrix.
struct Mat3 : Mtx33 {
    Mat3(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
struct M4 {
    F32 m[4][4];
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
static inline float GY(const Vec3f& v) { return v.y; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void AddZ(Vec3f& v, float d) { v.z += d; }
static inline void SetY(Vec3f& v, float d) { v.y = d; }
static inline void SetZ(Vec3f& v, float d) { v.z = d; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline bool Near(float a, float b) { return __builtin_fabsf(a - b) < 0.0000001f; }

struct Aabb {
    Vec3f lo, hi;
    Aabb() {}
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};
// Collision box of the object, with the frame it follows.
struct Box {
    S32 kind;
    Aabb b;
    F32 radius;
    GP(M33) rot;        // 0x158
    GP(Vec3f) pos;      // 0x15c
    void SetFrame(M33* r, Vec3f* p) { rot = r; pos = p; }
    void Set(const Aabb& s) {
        b.Set(s.lo, s.hi);
        radius = b.hi.Length();
        { Vec3f u, v, w; }   // unused, only its stack space remains
    }
};
// Fade record of a model.
struct Fade {
    char p0[0xa]; S16 rate; char pc[2]; U16 flags; char p10[8];
    F32 f18, f1c, f20, f24, f28, f2c;
    void Set18(float v);
    void Set1c(float v);
    void Set20(float v);
    void Set24(float v);
    void Set28(float v);
    void Set2c(float v);
    float Rate() { return 1000.0f / (float)rate; }
    void SetRate(float r)
    {
        if (r == 0.0f) rate = -1;
        else rate = (int)(1000.0f / r);
    }
};
struct Inst;
struct Sphere { U8 b0, b1; U16 flags; Vec3f c; F32 r; Aabb box; char p2c[0x64 - 0x2c]; S32 fade; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder {
    VS3(a)
    virtual void Update(Inst* i);      // vtable +0x20
    VS2(b)
    virtual Aabb* GetBox();            // vtable +0x38
};
// Render component of an object
struct Inst {
    U8 b0, flags; U16 h2; S32 mask[2]; S32 fc;
    M4 m;                                           // +0x10
    Vec3f center; F32 radius; Vec3f lo; Vec3f hi;   // +0x50
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };   // +0x78
    char p7c[0x90 - 0x7c];
    GP(Fade) fade;                                  // +0x90
    char p94[4];
    U16 f98, f9a;
    char p9c[8];
    F32 fa4, fa8, fac;
    char pb0[0xd0 - 0xb0];
    char name[0x20];                                // +0xd0
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    Aabb* GetBox(float d)
    {
        if (flags & 0x20) return bounder->GetBox();
        return &Lod(d)->box;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
struct Part { U8 b0, flags; U16 h2; char p4[0xb0 - 4]; };
struct Parts { S32 f0; S32 count; S32 f8; GP(Part) data; int Count() { return count; } Part& At(int i) { return data[i]; } };
// Chain node of the simulation, 0x6c bytes.
struct Node { S32 f0; U32 flags; char p8[0x4c]; F32 invLen; char p58[0x14]; };
struct Chain {
    GP(Chain) next; S32 f4; S32 count; char pc[0x3c - 0xc]; GP(Node) nodes; char p40[8]; Vec3f gravity;
    char p54[0x17c - 0x54]; GP(Chain) sub;
    void SetFlags(int i, U32 f) { if (i >= 0 && i < count) nodes[i].flags = f; }
    void SetLength(int i, float len) { if (i >= 0 && i < count && !IsZero(len, 1.0f)) nodes[i].invLen = 1.0f / len; }
    int Count() { return count; }
};
struct Chains { GP(Chain) first; };
struct Geo { S32 a, b; };
struct Loader { char p0[0x30]; S32 f30; S32 world; };
extern "C" Fade* TextureAnim__CreateForSet(int a);
extern "C" void TextureAnim__RefreshUvFlag(Fade* q);
inline void Fade::Set18(float v) { f18 = v; TextureAnim__RefreshUvFlag(this); }
inline void Fade::Set1c(float v) { f1c = v; TextureAnim__RefreshUvFlag(this); }
inline void Fade::Set20(float v) { f20 = v; TextureAnim__RefreshUvFlag(this); }
inline void Fade::Set24(float v) { f24 = v; TextureAnim__RefreshUvFlag(this); }
inline void Fade::Set28(float v) { f28 = v; TextureAnim__RefreshUvFlag(this); }
inline void Fade::Set2c(float v) { f2c = v; TextureAnim__RefreshUvFlag(this); }
struct ObjBase {
    char p0[0x28]; S32 f28; char p2c[4];
    VS8(a) VS3(b)
    virtual void Hide(int);            // vtable +0x60
    VS8(c)
    virtual void Reset();              // vtable +0xa8
};
struct Obj : ObjBase {
    Vec3f pos;          // 0x34
    M33 rot;            // 0x40
    Vec3f f64;          // 0x64
    Vec3f rate;         // 0x70
    char p7c[4];
    GP(Inst) inst;      // 0x80
    S32 f84, f88;
    char p8c[0xa0 - 0x8c];
    GP(Chains) chains;  // 0xa0
    GP(Parts) parts;    // 0xa4
    char pa8[0x108 - 0xa8];
    U32 save;           // 0x108
    char p10c[0x138 - 0x10c];
    Box box;            // 0x138
    char p160[0x1b0 - 0x160];
    S32 f1b0, f1b4;
    char name[0x20];    // 0x1b8
    char geoName[0x20]; // 0x1d8
    S32 f1f8, f1fc, f200, f204;
    S32 turned;         // 0x208
    S32 f20c, f210, f214, f218, f21c, f220, f224, f228, f22c, f230, f234, f238, f23c, f240, f244, f248, f24c, f250, f254;
    S32 onStage;        // 0x258
    S32 f25c, f260;
    S32 configured;     // 0x264
    S32 f268, f26c, f270, f274, f278;
    Vec3f world;        // 0x27c
    Vec3f local;        // 0x288
    Vec3f offset;       // 0x294
    Vec3f ang;          // 0x2a0
    Vec3f f2ac;
    Vec3f f2b8;
    Vec3f scale;        // 0x2c4
    Vec3f size;         // 0x2d0
    char p2dc[0x2e8 - 0x2dc];
    Vec3f f2e8, f2f4;
    char p300[4];
    F32 f304;
    Vec3f f308;
    char p314[0x36c - 0x314];
    S32 f36c, f370, f374, f378, f37c;
    Vec3f f380;
    F32 f38c, f390;
    Vec3f half;         // 0x394
    F32 radius;         // 0x3a0
    S32 f3a4;
    char p3a8[0x3b8 - 0x3a8];
    S32 f3b8;
    char p3bc[8];
    Vec3f f3c4;
    char p3d0[0x3f0 - 0x3d0];
    S32 f3f0, f3f4;
    S32 phase[3];       // 0x3f8
    GP(Inst) templ;     // 0x404
    S32 visSet;         // 0x408
    void Xf(Vec3f& d, const Vec3f& v) const { d = v * rot + pos; }
    Vec3f& Ang() { return ang; }
    void SetBox(const Aabb& b, int fixed)
    {
        box.Set(b);
        f270 = fixed;
        if (f270 == 0) Xf(world, local);
    }
    Vec3f& Size() { return size; }
    // Copies the fade distances and the fade rate of the template.
    void CopyFade()
    {
        if (templ && templ->fade && (templ->fade->flags & 1)) {
            if (!inst->fade) {
                inst->fade = TextureAnim__CreateForSet(inst->sphere->fade);
                if (!inst->fade) return;
            }
            inst->fade->Set18(templ->fade->f18);
            inst->fade->Set24(templ->fade->f24);
            inst->fade->Set1c(templ->fade->f1c);
            inst->fade->Set28(templ->fade->f28);
            inst->fade->Set20(templ->fade->f20);
            inst->fade->Set2c(templ->fade->f2c);
        }
        Fade* q = inst->fade;
        if (q) {
            if (templ && templ->fade) q->SetRate(templ->fade->Rate());
            else q->rate = -1;
        }
    }
    void SetSave(U32 bits) { save = bits | (save & 0xffffff); }
    void Shift(const Vec3f& d)
    {
        local += d * Mat3(scale);
        Xf(world, local);
    }
};
extern "C" {
extern char gAttrReader[];   // level stream
extern char gDataPath[];   // resource manager (+0 current path)
extern Loader lbl_803D6A08;
extern char lbl_803A8040[];   // alternate geometry path
extern S32 gConsole, gActorMgr;
extern const U32 lbl_80407054, lbl_80407058, lbl_80407060;
extern F32 lbl_80406F68;      // pi
extern F32 lbl_80406F6C;      // 2*pi
extern F32 lbl_80406F88;      // one degree
char* strcpy(char*, const char*);
float sinf(float);     // sinf
float cosf(float);     // cosf
int strcasecmp(const char*, const char*);
int strcmp(const char*, const char*);
char* strcpy(char* dst, const char* src);   // out a1=1
char* strncpy(char* dst, const char* src, int n);
void CmdCon__PrintNotify(int out, const char* fmt, ...);
int LoadContext__SetBasePath(char* mgr, const char* path);
Geo* LoadModelDBL(char* mgr, const char* name, const char* path, int a);
Inst* fn_801CBA50(char* mgr, const char* name, int a, int b);
void fn_801E1DF8(char* s, int a, int b);
void fn_801E1DFC(char* s);
void AttribReader_BeginSection(char* s, const char* sect);
int Attr_ReadInt(char* s, const char* k, const char* d);
float Attr_ReadFloat(char* s, const char* k, const char* d);
char* Attr_ReadString(char* s, const char* k, const char* d);
Vec3f* PropertyStream__ReadVector(char* s, const char* k, const char* d);
char* fn_801E1F28(char* s);
void fn_802020A8(Obj* p, const char* name);
int fn_80204F30(Obj* p);
int fn_80205190(Obj* p, float f);
void fn_802052A4(Obj* p, float f);
int fn_802053BC(Obj* p, float f);
void fn_802054D4(Obj* p);
void fn_80205600(Obj* p, float f);
void fn_80205680(Obj* p, float f);
void fn_80205704(Obj* p, float f);
void fn_8020669C(Obj* p, float f);
void fn_802066D8(Obj* p, float f);
void fn_80206714(Obj* p, float f);
void fn_8020679C(Obj* p, const Vec3f* s);   // in a2=3
char* fn_80207D58(Obj* p, const char* s, int a);
void CSimple_UpdateCollisionMask(Obj* p);
int Matrix3__ToEulerAngles(M33* m, Vec3f* ang);
int fn_8020F088(M4* src, M33* rot, Vec3f* pos, F32* sx, F32* sy, F32* sz, F32* a, F32* b, F32* c);   // out a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
void fn_8023AE1C(Obj* p, const char* set);
void fn_8023AE8C(Obj* p, int set);
int fn_8023B764(Obj* p, const char* sub, const char* motion, const char* script, int action, int a, int b);
void fn_8023CE74(Obj* p, float f);
int fn_802503A4(Obj* p, Geo* geo);
void fn_80252418(Obj* p);
void Cast__AddProtagonist(int list, Obj* p);
void Database__GetReferenceStorage(Inst* tmpl, Geo* geo);
void TextureAnim__RefreshUvFlag(Fade* q);
Fade* TextureAnim__CreateForSet(int a);
}
inline void M33::SetRotX(float a) {
    float s = sinf(a);
    float c = cosf(a);
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = c; m[5] = s;
    m[6] = 0.0f; m[7] = -s; m[8] = c;
}
inline void M33::SetRotY(float a) {
    float s = sinf(a);
    float c = cosf(a);
    m[0] = c; m[1] = 0.0f; m[2] = -s;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = s; m[7] = 0.0f; m[8] = c;
}
inline void M33::SetRotZ(float a) {
    float s = sinf(a);
    float c = cosf(a);
    m[0] = c; m[1] = s; m[2] = 0.0f;
    m[3] = -s; m[4] = c; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
}
// Rotation about one axis.
struct RotY : M33 { RotY(float a) { SetRotY(a); } };
struct RotZ : M33 { RotZ(float a) { SetRotZ(a); } };
inline void M33::RotateY(float a) { RotY r(a); Mul(r); }
inline void M33::RotateZ(float a) { RotZ r(a); Mul(r); }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
#define UNSET 3.39e38f
#define ST gAttrReader
#define MGR gDataPath

static inline void GetPath(char* d) { strcpy(d, PORT_F(char*, MGR, 0)); }
// Sets up a placed object from the level stream: instance name, template or replacement geometry, model flags of the
// template, fade distances, rotations, bounds, initial position, save attributes, visibility set and the sections
// simple_info, animation and bounding_box. Returns 0 when the name or the geometry is missing.
extern "C" int fn_80202138(Obj* p)
{
    char* name = p->name;
    float f;
    char* s;
    fn_801E1DF8(ST, p->f1b4, p->f1b0);
    p->f3f0 = 2;
    p->f248 = 1;
    p->f3f4 = 0;
    if (p->configured) name = fn_801E1F28(ST);
    if (!name) {
        CmdCon__PrintNotify(gConsole, ">>>>>>>>>>>>>>No instance name found in XML/OA entity\n<<<<<<<<<<<<<<<<");
        return 0;
    }
    if (p->configured) p->templ = fn_801CBA50(MGR, name, 0, 0);

    int own = 0;
    Geo geo;
    if (!p->templ) {
        const char* used = name;
        char* path = lbl_803A8040;
        if (!*path) path = 0;
        Geo* g = LoadModelDBL(MGR, name, path, 0);
        if (!g) {
            if (p->configured) {
                fn_801E1DFC(ST);
                used = Attr_ReadString(ST, "model_name", "model_name");
                if (used) g = LoadModelDBL(MGR, used, path, 0);
            }
            if (!g) {
                CmdCon__PrintNotify(gConsole, ">>>>>>>>>>>>>Could not find replace geometry for instance %s<<<<<<<<<<<<<<<<<<<\n", name);
                return 0;
            }
        }
        geo = *g;
        own = 1;
        fn_802020A8(p, used);
    } else {
        p->inst->f98 = p->templ->f98;
        p->inst->f98 = p->templ->f98;
        Database__GetReferenceStorage(p->templ, &geo);
        fn_801E1DFC(ST);
        if (Attr_ReadInt(ST, "replace_model", "replace_model")) {
            const char* s = Attr_ReadString(ST, "model_name", "unsupported_key");
            if (!s || !*s || !strcmp(s, "None")) {
                s = Attr_ReadString(ST, "env_name", "unsupported_key");
                if (!s || !*s || !strcmp(s, "None")) s = (char*)geo.a + 0x30;
            }
            const char* alt = Attr_ReadString(ST, "alternate_load_path", "unsupported_key");
            if (alt && !*alt) alt = 0;
            Geo* g = LoadModelDBL(MGR, s, alt, 0);
            if (g) {
                geo = *g;
                own = 1;
                fn_802020A8(p, s);
            }
        }
    }
    lbl_803D6A08.f30 = 0;
    int ok = fn_802503A4(p, &geo);
    lbl_803D6A08.f30 = 1;
    if (!ok) return 0;

    if (p->templ) {
        F32 sx, sy, sz, a, b, c;
        fn_8020F088(&p->templ->m, &p->rot, &p->pos, &sx, &sy, &sz, &a, &b, &c);
        if (!(__builtin_fabsf(sx - 1.0f) >= 0.0001f)) sx = 1.0f;
        if (!(__builtin_fabsf(sy - 1.0f) >= 0.0001f)) sy = 1.0f;
        if (!(__builtin_fabsf(sz - 1.0f) >= 0.0001f)) sz = 1.0f;
        p->size.Set(sx, sy, sz);
    }
    Zero(p->f64);
    strcpy(p->inst->name, name);

    if (!p->templ || own) {
        for (int i = 0; i < 2; i++) p->inst->mask[i] = 0;
    } else {
        for (int i = 0; i < 2; i++) p->inst->mask[i] = p->templ->mask[i];
        p->inst->flags &= ~1;
        p->inst->flags |= p->templ->flags & 1;
        p->inst->h2 &= ~0x80;
        p->inst->h2 |= p->templ->h2 & 0x80;
    }
    if (p->templ) {
        p->inst->h2 &= ~0x7640;
        p->inst->h2 |= p->templ->h2 & 0x7640;
        p->inst->flags &= ~0x80;
        p->inst->flags |= p->templ->flags & 0x80;
        if (p->parts) {
            for (int i = 0; i < p->parts->Count(); i++) {
                Part& e = p->parts->At(i);
                e.h2 &= ~0x7640;
                e.h2 |= p->templ->h2 & 0x7640;
                e.flags &= ~0x80;
                e.flags |= p->templ->flags & 0x80;
            }
        }
        p->inst->f9a = p->templ->f9a;
        p->inst->fa4 = p->templ->fa4;
        if ((p->inst->sphere->flags & 0x100) && p->templ->f9a == 0) {
            p->inst->f9a |= 7;
            p->inst->fa4 = 1.0f;
        }
        float dist = p->templ->fac;
        if (!Near(dist, UNSET) && !Near(dist, 0.0f)) p->inst->fac = dist;
        fn_801E1DFC(ST);
        AttribReader_BeginSection(ST, "InstanceSettings");
        float fadeDist = Attr_ReadFloat(ST, "simple_fadeout_distance", "simple_fadeout_distance");
        if (!Near(fadeDist, UNSET) && !Near(fadeDist, 0.0f)) p->inst->fac = fadeDist;
        if (p->inst->fac == 0.0f) {
            fadeDist = Attr_ReadFloat(ST, "simple_close_fadeout_distance", "simple_close_fadeout_distance");
            if (!Near(fadeDist, UNSET) && !Near(fadeDist, 0.0f)) p->inst->fac = -fadeDist;
        }
    } else {
        if (p->inst->sphere->flags & 0x100) {
            p->inst->f9a |= 7;
            p->inst->fa4 = 1.0f;
        }
    }

    p->CopyFade();
    Zero(p->rate);
    p->f20c = 0;
    p->f210 = 0;
    p->f214 = 0;
    Zero(p->f2b8);
    p->f218 = 0;
    Zero(p->f2e8);
    Zero(p->f2f4);
    p->f224 = 0;
    p->f228 = 0;
    p->f22c = 0;
    p->f230 = 0;
    p->f234 = 0;
    p->f304 = 0.0f;
    p->f238 = 0;
    p->f26c = 0;
    fn_80207D58(p, "Default", 0);
    p->f268 = 0;
    p->f24c = 0;
    p->f3a4 = 0;
    p->f3b8 = 0;
    p->f3c4.Set(UNSET, UNSET, UNSET);
    Matrix3__ToEulerAngles(&p->rot, &p->ang);
    p->turned = 0;
    {
        float x = WrapPi(p->Ang().x);
        float y = WrapPi(p->Ang().y);
        float z = WrapPi(p->Ang().z);
        p->Ang().Set(x, y, z);
    }
    p->f36c = 0;
    p->f370 = -1;

    Vec3f lo, hi;
    lo = p->inst->GetBox(0.0f)->lo;
    hi = p->inst->GetBox(0.0f)->hi;
    Vec3f half = (hi - lo) * 0.5f;
    p->local = lo + half;
    if (!(__builtin_fabsf(GY(lo)) >= 0.001f)) SetY(p->local, half.y);
    p->offset = p->local;
    Aabb b;
    b.lo = Neg(half);
    b.hi = half;
    p->SetBox(b, 0);
    p->box.SetFrame(&p->rot, &p->world);
    p->half = p->box.b.hi;
    p->radius = p->inst->radius;
    p->scale.Set(1.0f, 1.0f, 1.0f);
    if (p->Size().x != 1.0f || p->Size().y != 1.0f || p->Size().z != 1.0f) {
        PORT_TEMP(Vec3f, s)(1.0f, 1.0f, 1.0f);
        fn_8020679C(p, &s);
    }
    if (p->templ && (p->templ->h2 & 1)) p->Hide(1);
    p->f374 = 0;
    p->f378 = 0;
    p->f28 = 0;
    Zero(p->f308);
    p->f23c = 0;
    p->f240 = 0;
    p->f25c = 0;
    Zero(p->f380);
    p->f38c = 0.0f;
    p->f390 = 0.0f;

    if (p->configured) {
        strcpy(p->name, "No name");
        fn_801E1DFC(ST);
        AttribReader_BeginSection(ST, "simple_info");
        s = Attr_ReadString(ST, "env_name", "name");
        if (s && *s) {
            strncpy(p->name, s, 0x20);
            p->name[0x1f] = 0;
        }
        p->f1fc = -1;
        f = Attr_ReadFloat(ST, "simple_x_rotation", "x_rotation");
        if (f != UNSET) fn_8020669C(p, f * lbl_80406F88);
        f = Attr_ReadFloat(ST, "simple_y_rotation", "y_rotation");
        if (f != UNSET) fn_802066D8(p, f * lbl_80406F88);
        f = Attr_ReadFloat(ST, "simple_z_rotation", "z_rotation");
        if (f != UNSET) fn_80206714(p, f * lbl_80406F88);
        int v = Attr_ReadInt(ST, "simple_x_init_rotation_override", "x_init_rotation_override");
        if (v != 0x7fffffff && v) {
            f = Attr_ReadFloat(ST, "simple_x_init_rotation", "x_init_rotation");
            if (f != UNSET) fn_80205600(p, WrapPi(f * lbl_80406F88));
        }
        v = Attr_ReadInt(ST, "simple_y_init_rotation_override", "y_init_rotation_override");
        if (v != 0x7fffffff && v) {
            f = Attr_ReadFloat(ST, "simple_y_init_rotation", "y_init_rotation");
            if (f != UNSET) fn_80205680(p, WrapPi(f * lbl_80406F88));
        }
        v = Attr_ReadInt(ST, "simple_z_init_rotation_override", "z_init_rotation_override");
        if (v != 0x7fffffff && v) {
            f = Attr_ReadFloat(ST, "simple_z_init_rotation", "z_init_rotation");
            if (f != UNSET) fn_80205704(p, WrapPi(f * lbl_80406F88));
        }
        if (p->turned) {
            p->rot.SetRotX(p->ang.x);
            p->rot.RotateZ(p->Ang().z);
            p->rot.RotateY(p->Ang().y);
            p->turned = 0;
        }
        fn_80204F30(p);
        s = Attr_ReadString(ST, "SurfaceType", "SurfaceType");
        if (s && *s && strcasecmp(s, "none")) fn_80207D58(p, s, 0);
        if (Attr_ReadInt(ST, "simple_stiffen_chains", "stiffen_chains") == 1 && p->chains) {
            Chain* c = p->chains->first;
            while (c) {
                c->gravity.Set(0.0f, -9.81f, 0.0f);
                c->SetLength(0, 1.0f);
                c->SetFlags(0, lbl_80407054);
                for (int i = 1; i < c->Count(); i++) c->SetFlags(i, lbl_80407058 | lbl_80407060);
                if (c->next) c = c->next;
                else c = c->sub;
            }
        }

        fn_801E1DFC(ST);
        Vec3f pos;
        pos = *PropertyStream__ReadVector(ST, "unsupported_key", "initial_position");
        if (pos.x != UNSET) {
            p->pos = pos;
        } else {
            v = Attr_ReadInt(ST, "x_pos_override", "unsupported_key");
            if (v != 0x7fffffff && v) {
                f = Attr_ReadFloat(ST, "x_pos", "");
                if (Attr_ReadInt(ST, "x_pos_delta", "") == 0) p->pos.x = f;
                else p->pos.x += f;
            }
            v = Attr_ReadInt(ST, "y_pos_override", "unsupported_key");
            if (v != 0x7fffffff && v) {
                f = Attr_ReadFloat(ST, "y_pos", "");
                if (Attr_ReadInt(ST, "y_pos_delta", "") == 0) SetY(p->pos, f);
                else AddY(p->pos, f);
            }
            v = Attr_ReadInt(ST, "z_pos_override", "unsupported_key");
            if (v != 0x7fffffff && v) {
                f = Attr_ReadFloat(ST, "z_pos", "");
                if (Attr_ReadInt(ST, "z_pos_delta", "") == 0) SetZ(p->pos, f);
                else AddZ(p->pos, f);
            }
        }
        v = Attr_ReadInt(ST, "billboard", "unsupported_key");
        if (v != 0x7fffffff && v) {
            p->inst->h2 |= 0x8000;
            fn_80205680(p, 0.0f);
        }
    }
    if (p->configured) {
        char* s = Attr_ReadString(ST, "saveGameAttribs", "none");
        U32 bits = 0x10000000;
        if (s && strcasecmp(s, "respawner")) {
            bits = 0x40000000;
            if (!strcasecmp(s, "saveState")) bits = 0x20000000;
        }
        p->SetSave(bits);
    } else {
        p->SetSave(0x10000000);
    }
    p->Reset();
    fn_8023CE74(p, 0.0f);
    p->inst->Bounds();

    if (p->visSet != -2) {
        fn_8023AE8C(p, p->visSet);
    } else {
        int world = 1;
        char* set = 0;
        if (p->configured) {
            char* s = Attr_ReadString(ST, "visibility_set_placement", "unsupported_key");
            if (s && !strcasecmp(s, "world")) world = 0;
            set = Attr_ReadString(ST, "visibility_set_specific_set", "unsupported_key");
        }
        lbl_803D6A08.world = world;
        fn_8023AE1C(p, set);
        lbl_803D6A08.world = 0;
    }
    Cast__AddProtagonist(gActorMgr, p);
    p->f254 = 1;
    p->onStage = 0;
    p->f88 = 1;
    if (p->configured) {
        fn_801E1DFC(ST);
        AttribReader_BeginSection(ST, "simple_info");
        if (Attr_ReadInt(ST, "simple_non_protagonist", "non_protagonist") == 1) fn_80252418(p);
        if (Attr_ReadInt(ST, "always_on_stage", "always_on_stage") == 1) p->onStage = 1;
        fn_801E1DFC(ST);
        AttribReader_BeginSection(ST, "animation");
        s = Attr_ReadString(ST, "motion_filename", "motion_filename");
        if (s && *s && strcasecmp(s, "none")) {
            char* script = Attr_ReadString(ST, "script_filename", "script_filename");
            char* sub = Attr_ReadString(ST, "subdir", "subdir");
            int action = Attr_ReadInt(ST, "start_action", "start_action");
            PORT_TEMP0(char, old[0x100]);
            GetPath(old);
            LoadContext__SetBasePath(MGR, "environ\\");
            fn_8023B764(p, sub, s, script, (U16)action, 0, 0xffff);
            LoadContext__SetBasePath(MGR, old);
        }
        fn_801E1DFC(ST);
        AttribReader_BeginSection(ST, "bounding_box");
        if (Attr_ReadInt(ST, "bounding_x_override", "xsize_enable") == 1)
            fn_80205190(p, Attr_ReadFloat(ST, "bounding_x_size", "xsize"));
        if (Attr_ReadInt(ST, "bounding_y_override", "ysize_enable") == 1)
            fn_802052A4(p, Attr_ReadFloat(ST, "bounding_y_size", "ysize"));
        if (Attr_ReadInt(ST, "bounding_z_override", "zsize_enable") == 1)
            fn_802053BC(p, Attr_ReadFloat(ST, "bounding_z_size", "zsize"));
        if (Attr_ReadInt(ST, "bounding_tight_xz", "tightxz") == 1) fn_802054D4(p);
        f = Attr_ReadFloat(ST, "bounding_x_center", "xcenter");
        if (f != UNSET) p->Shift(Vec3f(f, 0.0f, 0.0f));
        f = Attr_ReadFloat(ST, "bounding_y_center", "ycenter");
        if (f != UNSET) p->Shift(Vec3f(0.0f, f, 0.0f));
        f = Attr_ReadFloat(ST, "bounding_z_center", "zcenter");
        if (f != UNSET) p->Shift(Vec3f(0.0f, 0.0f, f));
        const char* keys[3] = { "phase1_enable", "phase2_enable", "phase3_enable" };
        const char* alts[3] = { "Phase 1", "Phase 2", "Phase 3" };
        for (int i = 0; i < 3; i++) {
            int on = 0;
            char* s = Attr_ReadString(ST, keys[i], alts[i]);
            if (!s || strcmp(s, "False")) on = 1;
            p->phase[i] = on;
        }
    }
    p->f274 = 0;
    p->f278 = 0;
    CSimple_UpdateCollisionMask(p);
    return 1;
}
