#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"

struct Mat33 {
    F32 m[9];
    Mat33& operator=(const Mat33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Skeleton {
    char p0[0x40];
    Vec3f pos;
    Mat33 rot;
    char p70[0x84 - 0x70];
    S32 hasSaved;
    F32 blend, now;
    char p90[4];
    Vec3f pos2;
    Mat33 rot2;
};
struct Mat44 { F32 m[16]; Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); } };
struct Target { char p0[0x10]; Mat44 mtx; };
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Target) target;
    char p84[0x4fc - 0x84];
    char lookAt[4];
};
struct Avatar {
    char p0[0x5bc4];
    GP(Skeleton) bones;
    char p5bc8[0x64dc - 0x5bc8];
    GP(Actor) actor;
};
struct Look {
    GP(Avatar) avatar;
    char p4[4];
    char state[0x130 - 8];
    GP(Actor) actor;
    Vec3f dir;
    F32 restPitch, restYaw;
    F32 pitch, yaw;
    Vec3f eye;
    F32 zoom, fov;
    GP(void) quads[4];
};
struct Hud { char p0[0x1a8]; GP(void) scene; };
struct Game { char p0[0x388c]; GP(Hud) hud; };
extern "C" {
extern F32 lbl_80406F68;             // pi
extern GP(char) lbl_80404EDC;
extern GP(Game) lbl_80404F64;
extern Vec3f lbl_803D6148;
extern char lbl_803D53E4[];
extern S32 lbl_80404CE0;
extern S32 lbl_80405B44, lbl_80405B48, lbl_80405B4C;   // guards of the function-level statics
extern Vec3f lbl_803BE9AC;            // eye offset
extern Vec3f lbl_803BE9B8[4][4];      // corners of the four screen quarters
extern Vec2f lbl_803BEA78[4];         // and their texture coordinates
void fn_8010F194(void*, void*);
void fn_8005559C(void*, int, float, int);
int fn_80214620(void*, int);
char* fn_8021467C(void*, int);
Vec3f* fn_80217598(void*);
void fn_80217548(void*, const Vec3f&);
void fn_80217568(void*, Vec3f*);
Vec3f* fn_80217590(void*);
int fn_802174F8(void*, Vec3f*);
int fn_80190E70(const char*);                         // strlen
Target* fn_801CBA50(void*, const char*, int, int);
Actor* fn_801D5A28(const char*);
float fn_8018C24C(float, float);                      // atan2f
float fn_8018D424(float);                             // sinf
float fn_8018D25C(float);                             // cosf
int fn_80066874(void);
float fn_800679F0(float);
int fn_8029F1D4(void*);
void* fn_8029FEEC(int);
void* fn_8029F2E4(void*, int, int, int, Vec3f*, Vec2f*, S32*, int);
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(d.x * d.x + d.z * d.z); }
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Pitch(const Vec3f& v) { float y = v.y; return Atan2(y, LenXZ(v)); }

// Enter the free-look view: camera at the actor's head, aimed at its named target or along the
// avatar's facing; sets up the four quads of the scope overlay.
extern "C" void fn_80004438(Look* p) {
    fn_8010F194(p->avatar, p->state);
    p->actor = p->avatar->actor;
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0.0f, 0);

    Skeleton* sk = p->avatar->bones;
    if (fn_80214620((char*)sk + 0x70, 4)) {
        sk->now = 0.0f;
        if (sk->hasSaved) {
            sk->now = sk->blend;
            sk->pos2 = sk->pos;
            sk->rot2 = sk->rot;
        }
    }
    char* view = fn_8021467C((char*)(Skeleton*)p->avatar->bones + 0x70, 4);
    p->eye = *fn_80217598(view);
    if (!lbl_80405B44) {
        lbl_803BE9AC.Set(0.0f, 2.0f, 0.0f);
        lbl_80405B44 = 1;
    }
    fn_80217548(view, p->actor->pos + lbl_803BE9AC);
    fn_80217568(view, &lbl_803D6148);

    Target* t = 0;
    if (fn_80190E70(p->actor->lookAt)) t = fn_801CBA50(lbl_803D53E4, p->actor->lookAt, 0, 0);
    if (!t) {
        Actor* o = fn_801D5A28(p->actor->lookAt);
        if (o) t = o->target;
    }
    if (t) {
        p->dir = t->mtx.Pos() - *fn_80217590(view);
    } else {
        Skeleton* s = p->avatar->bones;
        float a = Atan2(-s->rot.m[6], -s->rot.m[8]);
        p->dir.Set(fn_8018D424(a), 0.0f, fn_8018D25C(a));
    }
    fn_802174F8(view, &p->dir);
    p->zoom = 25.0f;
    fn_80066874();
    p->fov = fn_800679F0(p->zoom);
    p->restYaw = Yaw(p->dir);
    p->restPitch = Pitch(p->dir);
    p->yaw = p->restYaw;
    p->pitch = p->restPitch;
    fn_8029F1D4(lbl_80404F64->hud->scene);

    // function-level statics; fn_8029F2E4 keeps pointers to them, so the host build fills the guest copies
#ifndef TAK2_HOST
    static Vec3f quads[4][4] = {
        { Vec3f(0.0f, 0.0f, 0.0f), Vec3f(0.5f, 0.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(0.0f, 0.5f, 0.0f) },
        { Vec3f(1.0f, 0.0f, 0.0f), Vec3f(0.5f, 0.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(1.0f, 0.5f, 0.0f) },
        { Vec3f(1.0f, 1.0f, 0.0f), Vec3f(0.5f, 1.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(1.0f, 0.5f, 0.0f) },
        { Vec3f(0.0f, 1.0f, 0.0f), Vec3f(0.5f, 1.0f, 0.0f), Vec3f(0.5f, 0.5f, 0.0f), Vec3f(0.0f, 0.5f, 0.0f) },
    };
    static Vec2f uv[4] = { Vec2f(-0.35f, 0.0f), Vec2f(1.0f, 0.0f), Vec2f(1.0f, 1.0f), Vec2f(-0.35f, 1.0f) };
#else
    Vec3f (*quads)[4] = lbl_803BE9B8;
    Vec2f* uv = lbl_803BEA78;
    if (!lbl_80405B48) {
        quads[0][0].Set(0.0f, 0.0f, 0.0f);
        quads[0][1].Set(0.5f, 0.0f, 0.0f);
        quads[0][2].Set(0.5f, 0.5f, 0.0f);
        quads[0][3].Set(0.0f, 0.5f, 0.0f);
        quads[1][0].Set(1.0f, 0.0f, 0.0f);
        quads[1][1].Set(0.5f, 0.0f, 0.0f);
        quads[1][2].Set(0.5f, 0.5f, 0.0f);
        quads[1][3].Set(1.0f, 0.5f, 0.0f);
        quads[2][0].Set(1.0f, 1.0f, 0.0f);
        quads[2][1].Set(0.5f, 1.0f, 0.0f);
        quads[2][2].Set(0.5f, 0.5f, 0.0f);
        quads[2][3].Set(1.0f, 0.5f, 0.0f);
        quads[3][0].Set(0.0f, 1.0f, 0.0f);
        quads[3][1].Set(0.5f, 1.0f, 0.0f);
        quads[3][2].Set(0.5f, 0.5f, 0.0f);
        quads[3][3].Set(0.0f, 0.5f, 0.0f);
        lbl_80405B48 = 1;
    }
    if (!lbl_80405B4C) {
        uv[0].x = -0.35f;
        uv[0].y = 0.0f;
        uv[1].x = 1.0f;
        uv[1].y = 0.0f;
        uv[2].x = 1.0f;
        uv[2].y = 1.0f;
        uv[3].x = -0.35f;
        uv[3].y = 1.0f;
        lbl_80405B4C = 1;
    }
#endif
    void* r = fn_8029FEEC(0x13);
    for (int i = 0; i < 4; i++)
        p->quads[i] = fn_8029F2E4(r, 0, 0xfffe, 0x20, quads[i], uv, &lbl_80404CE0, -1);
}
