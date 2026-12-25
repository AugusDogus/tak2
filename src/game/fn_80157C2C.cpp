// ppcdiff-sweep: poke=a1+0x11c PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x11c=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x11c=2 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x11c=2 PPC_RET=fn_80054FD4=1
#include "port/types.h"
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
extern "C" int fn_80214620(void*, int);  // camera mode switch
struct Camera {
    char p0[0x40];
    Vec3f pos;
    Mat33 rot;
    char modes[0x14];
    S32 hasSaved;
    F32 blend, now;
    char p90[4];
    Vec3f pos2;
    Mat33 rot2;
    void SetMode(int mode)
    {
        if (fn_80214620(modes, mode)) {
            now = 0.0f;
            if (hasSaved) {
                now = blend;
                pos2 = pos;
                rot2 = rot;
            }
        }
    }
};
struct Powers {
    char p0[0x1b8];
    GP(char) cur;
    int Active() { int r = 1; if (cur == 0) r = 0; return r; }
};
struct Model { char p0[0x104]; U32 flags; };
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;
    Vec3f f70;
    char p7c[4];
    GP(Model) model;
    char p84[0x2e8];
    F32 yaw;
    char p370[0x5854];
    GP(Camera) cam;
    char p5bc8[0x30];
    GP(Powers) powers;
};
struct Catapult {
    char p0[0x34];
    Vec3f pos;
    char p40[0x40];
    GP(Model) model;
    char p84[0x220];
    F32 yaw;
};
struct Mover {
    char p0[0x27e4];
    S32 f27e4;
    char p27e8[0xc];
    S32 f27f4;
    char p27f8[0x4c];
    Vec3f pos;
};
struct State {
    GP(Player) pl;
    char p4[0xec];
    GP(Mover) mover;
    char pf4[0x20];
    GP(Catapult) cat;
    S32 f118;
    S32 mode;
    char p120[4];
    F32 f124;
};
struct Hud {
    char p0[0x118];
    S32 f118;
    char p11c[0x40];
    char hints[0x5344];
    GP(char) f54a0;
};
extern "C" {
extern GP(Hud) lbl_80404EDC;
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F88;           // pi / 180
void fn_8010F194(Player*, void*);
int fn_8011BC54(Powers*, char*, int, float);
void fn_801187FC(Player*, int, int, int, int, int);
int fn_80054FD4(char*, const char*);
void fn_80055000(char*, const char*, int);
void fn_8003AEE4(char*, const char*, int, int, int);
void fn_8029D624(Model*, int);
float fn_8018C24C(float, float);         // atan2f
char* fn_8021467C(char*, int);
void fn_800FC350(char*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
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
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// catapult ride state: enter
extern "C" void fn_80157C2C(State* s)
{
    fn_8010F194(s->pl, 0);
    Zero(s->pl->vel);
    s->f118 = 0;
    s->f124 = 0.0f;
    Powers* w = s->pl->powers;
    if (w->Active()) fn_8011BC54(w, w->cur, 0, 1.0f);
    int started = 0;
    switch (s->mode) {
    case 1:
        fn_801187FC(s->pl, 0x100, 1, 1, 0, 1);
        break;
    case 2: {
        if (lbl_80404EDC->f118 == 1 && (s->cat->model->flags & 0x100)
            && fn_80054FD4(lbl_80404EDC->hints, "cutCATAP") != 1) {
            fn_80055000(lbl_80404EDC->hints, "cutCATAP", 1);
            fn_8003AEE4(lbl_80404EDC->f54a0, "brcatap", 0, 0, 1);
            s->mode = 0;
            break;
        }
        fn_801187FC(s->pl, 0x4600, 1, 1, 0, 1);
        started = 1;
        fn_8029D624(s->pl->model, 0);
        Camera* c = s->pl->cam;
        float yaw = Atan2(-c->rot.m[6], -c->rot.m[8]);
        float d = WrapPi(s->cat->yaw - yaw);
        if (__builtin_fabsf(d) < lbl_80406F88 * 30.0f) {
            float base = s->cat->yaw;
            float to;
            if (d > 0.0f) to = base + lbl_80406F88 * 30.0f;
            else to = base + lbl_80406F88 * -30.0f;
            yaw = to;
        }
        s->pl->yaw = yaw;
        s->pl->cam->SetMode(10);
        fn_800FC350(fn_8021467C(s->pl->cam->modes, 10));
        break;
    }
    case 3:
        fn_801187FC(s->pl, 0x4700, 1, 1, 0, 1);
        started = 1;
        fn_8029D624(s->pl->model, 0);
        break;
    case 4:
        fn_801187FC(s->pl, 0x4701, 1, 1, 0, 1);
        started = 1;
        fn_8029D624(s->pl->model, 0);
        break;
    }
    if (started) {
        s->mover->f27f4 = 5;
        s->mover->f27e4 = 4;
        s->pl->pos = s->cat->pos;
        s->mover->pos = s->pl->pos;
        s->pl->yaw = s->cat->yaw;
        Zero(s->pl->vel);
        Zero(s->pl->f70);
    }
}
