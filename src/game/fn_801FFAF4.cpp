// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5 PPC_CMPVALS=1 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x264=0
#include "port/types.h"
#include "math/vec.h"
struct Flag {
    U32 bits;
    Flag() {}
    Flag(const Flag& o) { bits = o.bits; }
    void operator|=(const Flag& o) { bits |= o.bits; }
};
inline Flag operator|(const Flag& a, const Flag& b) { Flag r; r.bits = a.bits | b.bits; return r; }
inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Returns the difference by value, as operator+= does.
inline Vec3f operator-=(Vec3f& v, const Vec3f& o) { Vec3f t = v - o; v = t; return t; }
struct M4 { F32 m[4][4]; Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); } };
struct Inst { char pad[0x10]; M4 m; };
struct Node { char pad[0x28]; Vec3f pos; };                                        // 0x34 bytes
struct Link { S32 f0; U32 flags; char pad[0x4c]; F32 invLen; char pad2[0xc]; F32 f64; char pad3[4]; };   // 0x6c bytes
struct Sim {
    char pad0[8]; S32 count; GP(Node) nodes; char pad1[0x3c - 0x10]; GP(Link) links; F32 f40, f44; Vec3f gravity;
    char pad2[0x1dc - 0x54];
    int Count() const { return count; }
    const Vec3f& Pos(int i) const { return nodes[i].pos; }
    void SetFlags(int i, U32 f) { if (i >= 0 && i < count) links[i].flags = f; }
    void Set40(float v) { f40 = v; }
    void Set44(float v) { f44 = v; }
    void SetLength(int i, float len) { if (i >= 0 && i < count && !IsZero(len, 1.0f)) links[i].invLen = 1.0f / len; }
    void Set64(int i, float v) { if (i >= 0 && i < count) links[i].f64 = v; }
};
struct Rope {
    char pad0[0x10]; Flag f10, layer; char pad1[0x64 - 0x18]; Vec3f f64, rate; char pad2[0x80 - 0x7c]; GP(Inst) inst;
    char pad3[0x128 - 0x84]; U32 f128; char pad4[0x264 - 0x12c]; S32 configured; char pad5[0x40c - 0x268];
    Sim sim;                                                   // 0x40c
    S32 flags, state, cur; GP(Vec3f) pts;                      // 0x5e8
    S32 f5f8, event; F32 delay, timer;
    S32 slippery, pump, f610, hasTarget;                       // 0x608
    F32 yaw; S32 swings; F32 dir; F32 swingTime; S32 kick; F32 power; S32 mode;   // 0x618
};
extern "C" {
extern char lbl_803D55F4[];   // level stream
extern char lbl_803D53E4[];   // resource manager
extern char lbl_803D5328[];   // event table
extern const Flag lbl_8040706C, lbl_80405BD8, lbl_80405BE8, lbl_80405BC4, lbl_80405BCC, lbl_8040705C, lbl_80407060;
extern const S32 lbl_80407054;
extern F32 lbl_80406F68;      // pi
int fn_80202138(Rope*);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
int fn_801E1E04(char*, const char*, const char*);
float fn_801E1E30(char*, const char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);
int fn_80190C20(const char*, const char*);   // strcmp
Vec3f* fn_801CC020(char*, const char*, int);
Inst* fn_801CBA50(char*, const char*, int, int);
int fn_8028BF70(char*, const char*);
int fn_8024FEF0(Sim*, Inst*, const char*, int);
void fn_8020099C(Rope*, Vec3f*);   // in a2=3
void fn_8020041C(Rope*);
int fn_80207D58(Rope*, const char*, int);
float fn_8018C24C(float, float);
}
#define ST lbl_803D55F4
#define MGR lbl_803D53E4
#define SETTING(key) fn_801E1E58(ST, key, key)
inline float Atan2(float y, float x)
{
    float r;
    if (x == 0.0f) {
        if (y == 0.0f) r = 0.0f;
        else if (!(y <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = fn_8018C24C(y, x);
    return r;
}

// Rope setup from the level stream section rope_info: options, the point or instance the rope is attached to and the
// target it is pulled toward, then the simulation with its per-link defaults. Returns 0 when the object cannot be set up.
extern "C" int fn_801FFAF4(Rope* p)
{
    if (!fn_80202138(p)) return 0;
    p->f128 = lbl_8040706C.bits;
    p->state = 2;
    p->flags = 0;
    p->slippery = 0;
    p->pump = 1;
    p->swings = 0;
    p->kick = 0;
    p->f610 = 1;
    p->dir = 1.0f;
    p->swingTime = 0.0f;
    p->hasTarget = 0;
    PORT_TEMP0(Vec3f, att);
    PORT_TEMP0(Vec3f, tgt);
    if (p->configured) {
        fn_801E1DFC(ST);
        fn_801E1E00(ST, "rope_info");
        { int on = 0; char* s = SETTING("rope_slippery"); if (s && fn_80190C20(s, "False")) on = 1; p->slippery = on; }
        { char* s = SETTING("rope_pump"); int on = 0; if (!s || !fn_80190C20(s, "True")) on = 1; p->pump = on; }
        {
            char* s = SETTING("rope_attach");
            if (s && !fn_80190C20(s, "True")) {
                char* type = SETTING("attach_type");
                char* name = SETTING("attach_name");
                if (type && *type && name && *name) {
                    if (!fn_80190C20(type, "point")) {
                        Vec3f* v = fn_801CC020(MGR, name, 0);
                        if (v) { att = *v; p->flags = 1; }
                    } else if (!fn_80190C20(type, "instance")) {
                        Inst* t = fn_801CBA50(MGR, name, 0, 1);
                        if (t) { att = t->m.Pos(); p->flags = 1; }
                    }
                }
                p->cur = fn_801E1E04(ST, "attach_node", "attach_node");
                if (p->cur == 0x7fffffff) p->cur = 0;
                { char* s = SETTING("attach_event"); if (s && *s) { p->flags |= 8; p->event = fn_8028BF70(lbl_803D5328, s); } }
                { char* s = SETTING("rope_leave_scene_reset"); if (!s || !fn_80190C20(s, "True")) p->flags |= 4; }
                {
                    char* s = SETTING("rope_timed_reset");
                    if (s && !fn_80190C20(s, "True")) {
                        p->flags |= 2;
                        p->delay = fn_801E1E30(ST, "rope_reset_time", "rope_reset_time");
                        if (p->delay == 3.39e38f) p->delay = 0.0f;
                    }
                }
                { char* s = SETTING("rope_allow_release"); if (!s || !fn_80190C20(s, "True")) p->flags |= 0x10; }
            }
        }
        {
            char* s = SETTING("rope_target");
            if (s && !fn_80190C20(s, "True")) {
                char* type = SETTING("rope_target_type");
                char* name = SETTING("rope_target_name");
                if (type && *type && name && *name) {
                    if (!fn_80190C20(type, "point")) {
                        Vec3f* v = fn_801CC020(MGR, name, 0);
                        if (v) { tgt = *v; p->hasTarget = 1; }
                    } else if (!fn_80190C20(type, "instance")) {
                        Inst* t = fn_801CBA50(MGR, name, 0, 0);
                        if (t) { tgt = t->m.Pos(); p->hasTarget = 1; }
                    }
                }
            }
        }
        { int on = 0; char* s = SETTING("rope_autoSwinger"); if (s && fn_80190C20(s, "False")) on = 1; p->swings = on; }
        if (p->swings) {
            float f = fn_801E1E30(ST, "rope_autoSwingStrength", "rope_autoSwingStrength");
            if (f != 3.39e38f) p->power = f;
        }
    }
    p->f10 |= lbl_80405BD8;
    p->f10 |= lbl_80405BE8;
    p->layer = lbl_80405BC4 | lbl_80405BCC;
    Zero(p->f64);
    Zero(p->rate);
    int root = 0;
    fn_8024FEF0(&p->sim, p->inst, "Rope", root);
    p->sim.Set40(450.0f);
    p->sim.Set44(1.0f);
    p->sim.gravity.Set(0.0f, -9.81f, 0.0f);
    p->sim.SetFlags(root, lbl_80407054);
    p->sim.SetLength(0, 1.0f);
    for (int i = 1; i < p->sim.Count(); i++) {
        p->sim.SetFlags(i, lbl_8040705C.bits | lbl_80407060.bits);
        p->sim.SetLength(i, 1.0f);
        p->sim.Set64(i, 0.1f);
    }
    if (p->flags & 1) {
        if (p->cur <= 0 || p->cur >= p->sim.Count()) p->flags = 0;
        else fn_8020099C(p, &att);
    }
    if (p->hasTarget) {
        tgt -= p->sim.Pos(0);
        p->yaw = Atan2(tgt.x, tgt.z);
    }
    fn_8020041C(p);
    fn_80207D58(p, "rope", 0);
    p->mode = 0;
    return 1;
}
