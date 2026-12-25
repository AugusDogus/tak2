#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_80202138=0
// ppcdiff-run: PPC_POKE=0x8040507C=0x92100000,0x92100000=0,0x92100608=0
// ppcdiff-run: PPC_POKE=0x8040507C=0x92100000,0x92100000=0,0x92100608=0,a1+0x264=1,a1+0x404=0,a1+0x24c=0
#include "math/vec.h"
#include "game/vtab.h"
struct Mtx44 {
    F32 m[16];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Box { Vec3f lo, hi; };
// Hanging curve: four control points, then per end the slope and the length of the handle (current, start, goal ...).
struct Cable {
    Vec3f p0, p1, p2, p3;
    F32 slope[2];                    // 0x30
    F32 len[2];                      // 0x38
    F32 slopeTo[2];                  // 0x40
    F32 slopeVel[2];                 // 0x48
    F32 lenTo[2];                    // 0x50
    F32 lenVel[2];                   // 0x58
    F32 slopeRest[2];                // 0x60
    F32 lenRest[2];                  // 0x68
    char p70[0x90 - 0x70];
};
// Per-size data shared by all bridges.
struct Shared {
    S32 ready;
    U8 bones[16];                    // 0x4
    Mtx44 mats[15];                  // 0x14
    Vec3f pos[15];                   // 0x3d4
    Vec3f ofs[2][16];                // 0x488
};
struct Found { U8 bones[16]; S32 gone[16]; };
struct Name { char s[16]; };
struct Setup { Mtx44 m; char p40[0xf0 - 0x40]; };
struct Inst { Mtx44 m; char p40[0xd8 - 0x40]; GP(Setup) setup; char pdc[4]; };
struct Rail { char p0[8]; S32 posts; };
struct BridgeV {
    char p0[0x30];
    VS8(a) VS8(b)
    virtual void Refresh();          // slot 16
    VS3(c)
    virtual void Place();            // slot 20
    VS8(d) VS8(e)
    virtual void Enable(int on);     // slot 37
};
struct Bridge {
    char p0[0x30];
    GP(void) vt;                     // 0x30, see BridgeV
    Vec3f pos;                       // 0x34
    Mtx33 rot;                       // 0x40
    Vec3f vel;                       // 0x64
    Vec3f spin;                      // 0x70
    char p7c[0x24c - 0x7c];
    S32 f24c, f250;
    char p254[0x264 - 0x254];
    S32 fromFile;                    // 0x264
    char p268[0x2a0 - 0x268];
    Vec3f ang;                       // 0x2a0
    char p2ac[0x404 - 0x2ac];
    S32 keepRot;                     // 0x404
    S32 f408;
    F32 f40c;
    S32 f410, f414;
    Vec3f from, to, span;            // 0x418
    F32 heading;                     // 0x43c
    S32 boards;                      // 0x440
    F32 length;                      // 0x444
    Cable cables[2];                 // 0x448
    F32 f568, f56c;
    char p570[0x578 - 0x570];
    S32 size;                        // 0x578
    GP(Shared) shared;               // 0x57c
    F32 slack, sag;                  // 0x580
    GP(Rail) rails[2];               // 0x588
    S32 posts;                       // 0x590
    Inst inst;                       // 0x594
    Setup setup;                     // 0x674
    char p764[4];
    U32 flags;                       // 0x768
};
extern "C" {
extern F32 lbl_80406F68;             // pi
extern F32 lbl_80406F88;             // pi / 180
extern GP(Shared) lbl_8040507C;      // per-size tables
extern char lbl_803D55F4[];          // parameter file
extern Mtx33 lbl_803D60B8;           // world matrix
int fn_80202138(Bridge*);
void fn_80207D58(Bridge*, const char*, int);
int fn_8018E650(char*, const char*, ...);                 // sprintf
int fn_8023B958(Bridge*, const char*, U8*);              // in a2=1 ign a2=0 out a3=1
void* fn_8023B9D0(Bridge*, int);                          // bone matrix
void fn_802AE4D8(void*, Mtx44*);
Vec3f fn_8023BAB8(Bridge* o, int a);
void fn_8020B34C(Bridge*);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);                     // select section
float fn_801E1E30(char*, const char*, const char*);
float fn_8018D424(float);                                 // sin
float fn_8018D25C(float);                                 // cos
float fn_8018C24C(float, float);                          // atan2
float fn_800A43A0(Bridge*, int);
void fn_8025145C(Bridge*, int);
int fn_8025155C(Bridge*, void*, Box*);                // in a3=6
void fn_80251C28(Bridge*);
int fn_800A2B4C(Bridge*, int, const char*);
void fn_800A2D9C(Bridge*);
void* memset(void*, int, unsigned long);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SubY(Vec3f& v, float y) { v.y -= y; }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Heading(const Vec3f& a, const Vec3f& b)
{
    float dx = b.x - a.x, dz = b.z - a.z;
    return Atan2(dx, dz);
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
// Suspension bridge: find the board bones (Board1.. or MissingBoard1.., up to 15), fill the shared per-size table on first
// use, read rotation and sag from the parameter file, lay out the two cables, build the collision boxes and the rails.
extern "C" int fn_800A1EB0(Bridge* o)
{
    int i;
    if (!fn_80202138(o))
        return 0;
    fn_80207D58(o, "Bridge", 0);
    int missing = 0;
    PORT_TEMP0(Found, fd);
    {
        PORT_TEMP0(Name, name);
        for (o->boards = 0; o->boards < 15; o->boards++) {
            fn_8018E650(name.s, "Board%d", o->boards + 1);
            fn_8023B958(o, name.s, &fd.bones[o->boards]);
            fd.gone[o->boards] = 0;
            if (fd.bones[o->boards] == 0xff) {
                fn_8018E650(name.s, "MissingBoard%d", o->boards + 1);
                fn_8023B958(o, name.s, &fd.bones[o->boards]);
                if (fd.bones[o->boards] != 0xff) {
                    missing++;
                    fd.gone[o->boards] = 1;
                }
            }
            if (fd.bones[o->boards] == 0xff) break;
        }
    }
    if (o->boards == 0)
        return 0;
    o->size = 0;
    switch (o->boards) {
    case 10: o->size = 0; break;
    case 15: o->size = 1; break;
    }
    o->shared = &lbl_8040507C[o->size];
    if (!o->shared->ready) {
        o->shared->ready = 1;
        for (i = 0; i < o->boards; i++) {
            o->shared->bones[i] = fd.bones[i];
            fn_802AE4D8(fn_8023B9D0(o, o->shared->bones[i]), &o->shared->mats[i]);
            o->shared->pos[i] = fn_8023BAB8(o, o->shared->bones[i]);
        }
    }
    if (!o->f24c) {
        o->f250 = 1;
        fn_8020B34C(o);
    }
    Zero(o->vel);
    Zero(o->spin);
    o->f410 = 0;
    o->f40c = 0.0f;
    o->sag = 1.0f;
    o->f414 = 0;
    o->slack = 0.0f;
    if (o->fromFile) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, "suspension_bridge_info");
        if (!o->keepRot) {
            float v = fn_801E1E30(lbl_803D55F4, "unsupported_key", "y_rotation");
            if (v != 3.39e38f) {
                SetY(o->ang, v * lbl_80406F88);
                SetRotY(o->rot, Y(o->ang));
            }
        }
        float v = fn_801E1E30(lbl_803D55F4, "suspension_bridge_sag", "sag");
        if (v != 3.39e38f) {
            o->sag = v;
            o->slack = (v - 1.0f) * 20.0f;
        }
    }
    switch (o->size) {
    case 0:
    default: o->length = 15.0f; break;
    case 1: o->length = 21.0f; break;
    }
    Vec3f d(fn_8018D424(Y(o->ang)) * o->length, 0.0f, fn_8018D25C(Y(o->ang)) * o->length);
    char unused[6];                  // never touched, but the original frame has room for it
    o->from = o->pos;
    o->to = o->pos + d;
    o->span = o->to - o->from;
    SetY(o->span, 0.0f);
    o->span = o->span * lbl_803D60B8;
    o->heading = Heading(o->from, o->to);
    for (int k = 0; k <= 1; k++) {
        Cable& c = o->cables[k];
        c.p0.Set(0.0f, 0.0f, 0.0f);
        c.p3.Set(0.0f, 0.0f, o->length);
        c.p1 = c.p0 + (c.p3 - c.p0) * 0.25f;
        c.p2 = c.p3 + (c.p0 - c.p3) * 0.25f;
        SubY(c.p1, 2.0f);
        SubY(c.p2, 2.0f);
        for (i = 0; i <= 1; i++) {
            c.slope[i] = fn_800A43A0(o, i);
            if (i == 0) c.len[i] = (c.p1 - c.p0).Length();
            else c.len[i] = (c.p2 - c.p3).Length();
            c.slopeRest[i] = c.slopeTo[i] = c.slope[i];
            c.slopeVel[i] = 0.0f;
            c.lenTo[i] = c.len[i];
            c.lenRest[i] = c.len[i];
            c.lenVel[i] = 0.0f;
        }
    }
    o->f568 = 0.0f;
    o->f56c = 0.0f;
    memset(&o->inst, 0, sizeof(o->inst));
    memset(&o->setup, 0, sizeof(o->setup));
    o->inst.setup = &o->setup;
    o->inst.m.SetIdentity();
    o->setup.m.SetIdentity();
    PORT_TEMP0(Box, whole);
    PORT_TEMP0(Box, board);
    whole.lo.Set(-0.1f, -1.5f, -1.0f);
    whole.hi.Set(0.1f, 1.5f, 1.0f);
    board.lo.Set(-0.1f, -0.75f, 0.5f);
    board.hi.Set(0.1f, 0.75f, 3.5f);
    fn_8025145C(o, o->boards - missing + 1);
    for (i = 0; i < o->boards; i++)
        if (!fd.gone[i]) fn_8025155C(o, fn_8023B9D0(o, o->shared->bones[i]), &board);
    fn_8025155C(o, &o->inst, &whole);
    fn_80251C28(o);
    ((BridgeV*)o)->Enable(1);
    fn_800A2B4C(o, 0, "railb");
    fn_800A2B4C(o, 1, "raila");
    o->posts = 0;
    for (i = 0; i <= 1; i++)
        if (o->rails[i]) o->posts = o->rails[i]->posts;
    if (o->posts) fn_800A2D9C(o);
    o->flags |= 0xa0000000;
    ((BridgeV*)o)->Place();
    ((BridgeV*)o)->Refresh();
    o->flags &= ~0x80000000;
    return 1;
}
