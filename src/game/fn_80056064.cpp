#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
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
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Clock {
    char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps;
    void SetMode(int m, int n = 0)
    {
        switch (mode) {
        case 0: level = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        }
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; level = 0.0f; break;
        case 1: mode = 1; steps = n; for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        case 2: mode = 2; steps = n; for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        }
    }
};
struct Rng { S32 a, b; };
struct Quad { Vec3f v[4]; };
struct Icons { S32 a, b, c, d; };
struct Color { U32 v; };
struct View { char p0[0x260]; Color bg; };
struct Page { char p0[0xc]; View view; View* GetView() { return &view; } };
struct Skel { char p0[0x10]; GP(char) root; };
struct Actor { char p0[0xc]; GP(Skel) skel; char p10[0x174 - 0x10]; GP(char) anim; };
struct Item { GP(Actor) actor; char p4[0x10]; U32 flags; };
struct Save {
    char p0[0x114];
    struct Load { S32 w0, w1; S32 shown; S32 next; S32 mode; } load;
    char p128[0x15c - 0x128];
    char seen[4];
};
// Light description passed to fn_8028AD28.
struct LightDesc { S32 type; Vec3f dir; F32 f10, f14, r, g, b; F32 p24[4]; };
extern "C" {
extern Clock lbl_803D525C;
extern S32 lbl_80404F44, lbl_80404F00, lbl_804063D0;
extern S32 lbl_80404F18;
extern F32 lbl_804063AC, lbl_804063B0, lbl_80404F34, lbl_804063D4, lbl_804063CC, lbl_804063C8, lbl_804063D8;
extern S32 lbl_804063BC, lbl_804063C0, lbl_804063C4, lbl_804063B4, lbl_804063B8, lbl_804063DC, lbl_804063E0;
extern U32 lbl_804063A8;
extern U8 lbl_80404F31, lbl_80404F30;
extern S32 lbl_80404F1C, lbl_80404F20, lbl_80404F24, lbl_80404F28, lbl_80404F2C;
extern S32 lbl_80404F04, lbl_80404F08, lbl_80404F0C, lbl_80404F10;
extern S32 lbl_804063A0, lbl_804063A4, lbl_8040639C, lbl_804058E4;
extern GP(Save) lbl_80404EDC;
extern Vec2f lbl_80405BB4;             // loading-screen camera angles
extern F32 lbl_80406F88;               // degrees -> radians
extern Rng lbl_80405F88;
extern S32 lbl_80405B80;
extern Quad lbl_803BF208;              // quad corners
extern Quad lbl_803C57BC;
extern Icons lbl_804048B0;
extern Vec3f lbl_803C571C, lbl_803C5728, lbl_803D6148, lbl_803C5710, lbl_803C578C;
extern Vec3f lbl_803C5798, lbl_803C57A4;
extern char lbl_803C5734[];              // camera
extern Item lbl_803C5774;                // scene root
extern Actor lbl_803C5544;               // loading actor
extern Vec3f lbl_803D613C;
extern char lbl_80404BD8[];
extern const Vec3f lbl_8034FFB8;         // ambient colour
int fn_80273AA0(const char*, int, int);
void fn_8029F1D4(int);
int fn_8029F2E4(int, int, int, int, Vec3f*, int, int, int);
void fn_8020C6D4(Vec3f*, Vec3f*, Vec3f*, char*);
void fn_8029B7E8(int);
int fn_8029A7A4(char*, int, int);
void fn_80281F58(Item*);
int fn_8029ACC0(Item*, int, int);
Page* fn_8029ABE0(int);
Color fn_802998F0(int, ...);
void fn_802B6F70(View*, int);
void fn_8029C088(int, int);
void fn_8029C0C0(int, int);
void fn_8029D508(void);
void fn_802BD578(int, int);
void fn_80055E14(void);
void fn_80299138(int, void (*)(void), char*);
unsigned fn_801BC6C4(void);
int fn_8019AA88(char*, void*, int);    // OSSendMessage
int fn_80054FD4(char*, const char*);
int fn_80055F20(char*, int);
int fn_80055FF4(char*, int);
void fn_800558FC(char*, int);
void fn_802AD1B4(char*);
void fn_802A6700(Actor*, int, int, int, int);
int fn_802B0D6C(char*, int, int);
int fn_80293088(const char*, Vec3f*, int, int, int, int, int, int, int);
int fn_80294F1C(int);
int fn_80293654(int);
float fn_801CDF9C(Rng*, float);          // random float below n
void fn_8028C858(int);
void fn_8028AB9C(Vec3f*);
int fn_8028AD28(LightDesc*);
}

// Loading screen set-up for the level loader o with frame time t: loading scene file, quad and
// two viewports, camera and scene root, normal game speed, the loading actor (animal by save
// state or the given one), background stars, spark trails and the ball, a random camera angle
// with the light direction derived from it, ambient and two directional lights (owns its literals).
extern "C" void fn_80056064(char* o, float t)
{
    lbl_80404F44 = 0;
    lbl_804063AC = t * 0.8f;
    lbl_80404F00 = 1;
    lbl_80404F18 = fn_80273AA0("fluff\\Loading.dbl", 0, 0);
    fn_8029F1D4(lbl_80404F18);
    static Vec3f quad[4] = {
        Vec3f(0.3f, 0.73f, 0.0f), Vec3f(0.7f, 0.73f, 0.0f),
        Vec3f(0.7f, 0.93f, 0.0f), Vec3f(0.3f, 0.93f, 0.0f)
    };
    lbl_803C57BC = *(Quad*)quad;
    lbl_804048B0.a = fn_8029F2E4(0, 1, 1, 0x38, quad, 0, 0, -1);
    lbl_804048B0.c = fn_8029F2E4(1, 1, 3, 0x38, quad, 0, 0, -1);
    lbl_803C571C.Set(0.0f, 0.5f, 2.2f);
    lbl_803C5728.Set(0.0f, 0.5f, 0.0f);
    fn_8020C6D4(&lbl_803C571C, &lbl_803C5728, &lbl_803D6148, lbl_803C5734);
    fn_8029B7E8(1);
    lbl_8040639C = fn_8029A7A4(lbl_803C5734, 0, 0);
    fn_80281F58(&lbl_803C5774);
    lbl_803C5774.flags |= 0x40000000;
    fn_8029ACC0(&lbl_803C5774, 0, 0);
    View* view = fn_8029ABE0(lbl_8040639C)->GetView();
    view->bg = fn_802998F0(0);
    fn_802B6F70(&fn_8029ABE0(lbl_8040639C)->view, 1);
    fn_8029C088(lbl_8040639C, 1);
    fn_8029C0C0(lbl_8040639C, 1);
    fn_8029D508();
    fn_802BD578(lbl_804058E4, 0xf);
    fn_80299138(4, fn_80055E14, o);
    void* msg = 0;
    lbl_803D525C.SetMode(3);
    lbl_804063A8 = fn_801BC6C4();
    lbl_804063B0 = 0.0f;
    fn_8019AA88(lbl_80404BD8, msg, 0);
    Save::Load* sv = &lbl_80404EDC->load;
    int who;
    if (!sv->shown) who = fn_80055F20(o, fn_80054FD4(lbl_80404EDC->seen, "takanimal"));
    else who = fn_80055FF4(o, sv->shown);
    fn_800558FC(o, who);
    lbl_80404F30 = 0xff;
    lbl_80404F31 = 0xff;
    lbl_80404F1C = 0;
    lbl_80404F20 = 0;
    lbl_80404F24 = 0;
    lbl_80404F28 = 0;
    lbl_80404F2C = 0;
    fn_802AD1B4(lbl_803C5544.skel->root);
    lbl_80404F34 = 1.0f;
    lbl_804063AC = t;
    lbl_804063C8 = 0.0f;
    lbl_804063CC = 1.0f / t;
    lbl_804063D4 = 1.0f / t;
    fn_802A6700(&lbl_803C5544, 0x3e8000b, 0, 0x40, -1);
    fn_802B0D6C(lbl_803C5544.anim, 1, 1);
    lbl_804063BC = 7;
    lbl_804063C0 = 1;
    lbl_804063C4 = 0;
    lbl_804063B4 = 0;
    lbl_804063B8 = 0;
    lbl_80404F08 = fn_80293088("LoadBGStars", &lbl_803D613C, 0, 0, 0, 0, 1, 0, -1);
    if (lbl_80404F08) fn_80294F1C(lbl_80404F08);
    lbl_80404F0C = fn_80293088("barrelexp_sparktrail", &lbl_803C5798, 0, 0, 0, 0, 0, 0, -1);
    if (lbl_80404F0C) {
        fn_80293654(lbl_80404F0C);
        fn_80294F1C(lbl_80404F0C);
    }
    lbl_80404F10 = fn_80293088("barrelexp_sparktrail", &lbl_803C57A4, 0, 0, 0, 0, 0, 0, -1);
    if (lbl_80404F10) {
        fn_80293654(lbl_80404F10);
        fn_80294F1C(lbl_80404F10);
    }
    lbl_804063D8 = 0.0f;
    lbl_804063DC = 0;
    lbl_804063E0 = 0;
    lbl_80404F04 = fn_80293088("LoadBall", &lbl_803C578C, 0, 0, 0, 0, 0, 0, -1);
    if (lbl_80404F04) fn_80294F1C(lbl_80404F04);

    lbl_80405BB4.x = (fn_801CDF9C(&lbl_80405F88, 10.0f) + 70.0f) * lbl_80406F88;
    lbl_80405BB4.y = lbl_80406F88 * 60.0f;
    if (lbl_804063D0) lbl_80405BB4.y = -lbl_80405BB4.y;
    M33 m;
    m.SetRotX(lbl_80405BB4.x);
    {
        M33 turn;
        M33& r = turn;
        r.SetRotY(lbl_80405BB4.y);
        m.Mul(r);
    }
    lbl_803C578C = lbl_803D6148 * m;
    lbl_803C578C *= 1.2f;
    lbl_803C578C += lbl_803C5710;
    lbl_803C578C.y += 0.5f;
    fn_8028C858(1);
    Vec3f amb = lbl_8034FFB8;
    fn_8028AB9C(&amb);
    LightDesc l;
    l.type = 5;
    l.dir.Set(0.0f, 1.0f, 0.0f);
    l.r = 0.5f;
    l.g = 0.8f;
    l.b = 0.7f;
    lbl_804063A0 = fn_8028AD28(&l);
    l.r = 0.6f;
    l.g = 0.6f;
    l.b = 0.4f;
    lbl_804063A4 = fn_8028AD28(&l);
    lbl_803C5774.actor = &lbl_803C5544;
    lbl_80404F44 = 1;
    lbl_803C5774.flags &= ~0x40000000;
    if (sv->mode == 2) fn_80055FF4(o, sv->next);
}
