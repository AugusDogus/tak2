#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Clock { char pad[0x28]; F32 rate; char pad2[0x10]; S32 mode; S32 count; };
struct Rng { S32 a, b; };
// Light description passed to fn_8028AD28.
struct LightDesc { S32 type; S32 f4; F32 f8; S32 fc; S32 f10; S32 f14; Vec3f col; };   // f10/f14 left unset, as in the original
extern "C" {
extern Clock lbl_803D525C;
extern S32 lbl_80404F44, lbl_80404F00, lbl_80405B80, lbl_804063D0;
extern GP(char) lbl_80404F18;
extern F32 lbl_804063AC, lbl_804063B0, lbl_80404F34, lbl_804063D4, lbl_804063CC;
extern S32 lbl_804063C8, lbl_804063D8;   // float 0.0 stored as a word
extern S32 lbl_804063BC, lbl_804063C0, lbl_804063C4, lbl_804063B4, lbl_804063B8, lbl_804063DC, lbl_804063E0;
extern U32 lbl_804063A8;
extern unsigned char lbl_80404F31, lbl_80404F30;
extern S32 lbl_80404F1C, lbl_80404F20, lbl_80404F24, lbl_80404F28, lbl_80404F2C;
extern GP(char) lbl_80404F04;
extern GP(char) lbl_80404F08;
extern GP(char) lbl_80404F0C;
extern GP(char) lbl_80404F10;
extern GP(char) lbl_804063A0;
extern GP(char) lbl_804063A4;
extern GP(char) lbl_8040639C;
extern GP(char) lbl_804058E4;
extern GP(char) lbl_80404EDC;               // save data
extern F32 lbl_80405BB4, lbl_80405BB8; // loading-screen camera angles
extern F32 lbl_80406F88;               // degrees -> radians
extern Rng lbl_80405F88;
extern Vec3f lbl_803BF208[4];            // quad corners
extern Vec3f lbl_803C57BC[4];
extern GP(char) lbl_804048B0[3];            // viewports
extern Vec3f lbl_803C571C, lbl_803C5728, lbl_803D6148, lbl_803C5710, lbl_803C578C;
extern Vec3f lbl_803C5798, lbl_803C57A4;
extern char lbl_803C5734[];              // camera
extern char lbl_803C5774[];              // scene root
extern char lbl_803C5544[];              // loading actor
extern char lbl_803D613C[];
extern char lbl_80404BD8[];
extern Vec3f lbl_8034FFB8;               // ambient colour
extern char lbl_8034F258[];              // "fluff\\Loading.dbl"
extern char lbl_8034FF7C[];              // "takanimal"
extern char lbl_8034FF88[];              // "LoadBGStars"
extern char lbl_8034FF94[];              // "barrelexp_sparktrail"
extern char lbl_8034FFAC[];              // "LoadBall"
char* fn_80273AA0(char*, int, int);
void fn_8029F1D4(void);
char* fn_8029F2E4(int, int, int, int, Vec3f*, int, int, int);
void fn_8020C6D4(Vec3f*, Vec3f*, Vec3f*, char*);
void fn_8029B7E8(int);
char* fn_8029A7A4(char*, int, int);
void fn_80281F58(char*);
void fn_8029ACC0(char*, int, int);
char* fn_8029ABE0(char*);
void fn_802998F0(S32*, int, ...);
void fn_802B6F70(char*, int);
void fn_8029C088(char*, int);
void fn_8029C0C0(char*, int);
void fn_8029D508(void);
void fn_802BD578(char*, int);
void fn_80055E14(void);
void fn_80299138(int, void (*)(void), char*);
unsigned fn_801BC6C4(void);
void fn_8019AA88(char*, int, int);
int fn_80054FD4(char*, char*);
int fn_80055F20(char*, int);
int fn_80055FF4(char*, ...);
void fn_800558FC(char*, int);
void fn_802AD1B4(char*);
void fn_802A6700(char*, int, int, int, int);
void fn_802B0D6C(char*, int, int);
char* fn_80293088(char*, void*, int, int, int, int, int, int, int);
void fn_80294F1C(char*);
void fn_80293654(char*);
float fn_801CDF9C(Rng*, float);          // random float below n
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
void fn_8028C858(int);
void fn_8028AB9C(Vec3f*);
char* fn_8028AD28(LightDesc*);   // in a1=9f ign a1=4 a1=5 (f10/f14 unset in the original too)
}
static inline void MulM(Mtx33& r, const Mtx33& a, const Mtx33& b)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = a.m[i * 3 + 0] * b.m[j] + a.m[i * 3 + 1] * b.m[3 + j] + a.m[i * 3 + 2] * b.m[6 + j];
}
static inline char* Effect(char* name, void* pos) { return fn_80293088(name, pos, 0, 0, 0, 0, 0, 0, -1); }

// Loading screen set-up for the level loader o with frame time t: loading scene file, quad and
// two viewports, camera and scene root, normal game speed, the loading actor (animal by save
// state or the given one), background stars, spark trails and the ball, a random camera angle
// with the light direction derived from it, ambient and two directional lights (owns its literals).
extern "C" void fn_80056064(char* o, float t)
{
    lbl_80404F44 = 0;
    lbl_804063AC = t * 0.8f;
    lbl_80404F00 = 1;
    lbl_80404F18 = fn_80273AA0(lbl_8034F258, 0, 0);
    fn_8029F1D4();
    if (!lbl_80405B80) {
        lbl_803BF208[0] = Vec3f(0.3f, 0.73f, 0.0f);
        lbl_803BF208[1] = Vec3f(0.7f, 0.73f, 0.0f);
        lbl_803BF208[2] = Vec3f(0.7f, 0.93f, 0.0f);
        lbl_80405B80 = 1;
        lbl_803BF208[3] = Vec3f(0.3f, 0.93f, 0.0f);
    }
    for (int i = 0; i < 4; i++) lbl_803C57BC[i] = lbl_803BF208[i];
    lbl_804048B0[0] = fn_8029F2E4(0, 1, 1, 0x38, lbl_803BF208, 0, 0, -1);
    lbl_804048B0[2] = fn_8029F2E4(1, 1, 3, 0x38, lbl_803BF208, 0, 0, -1);
    lbl_803C571C = Vec3f(0.0f, 0.5f, 2.2f);
    lbl_803C5728 = Vec3f(0.0f, 0.5f, 0.0f);
    fn_8020C6D4(&lbl_803C571C, &lbl_803C5728, &lbl_803D6148, lbl_803C5734);
    fn_8029B7E8(1);
    lbl_8040639C = fn_8029A7A4(lbl_803C5734, 0, 0);
    fn_80281F58(lbl_803C5774);
    F(unsigned, lbl_803C5774, 0x14) |= 0x40000000;
    fn_8029ACC0(lbl_803C5774, 0, 0);
    char* view = fn_8029ABE0(lbl_8040639C) + 0xc;
    int bg;
    fn_802998F0(&bg, 0);
    F(int, view, 0x260) = bg;
    fn_802B6F70(fn_8029ABE0(lbl_8040639C) + 0xc, 1);
    fn_8029C088(lbl_8040639C, 1);
    fn_8029C0C0(lbl_8040639C, 1);
    fn_8029D508();
    fn_802BD578(lbl_804058E4, 0xf);
    fn_80299138(4, fn_80055E14, o);

    Clock* c = &lbl_803D525C;
    switch (c->mode) {
    case 0:
        c->rate = 0.017f;
        break;
    case 1:
        for (int i = 0; i < c->count; i++) c->rate = c->rate + c->rate;
        break;
    case 2:
        if (c->count > 0) {
            float r = c->rate;
            for (int i = 0; i < c->count; i++) r *= 0.5f;
            c->rate = r;
        }
        break;
    }
    c->mode = 3;
    lbl_804063A8 = fn_801BC6C4();
    lbl_804063B0 = 0.0f;
    fn_8019AA88(lbl_80404BD8, 0, 0);
    char* sv = lbl_80404EDC + 0x114;
    int who;
    if (!F(int, sv, 8)) who = fn_80055F20(o, fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034FF7C));
    else who = fn_80055FF4(o);
    fn_800558FC(o, who);
    lbl_80404F31 = 0xff;
    lbl_80404F30 = 0xff;
    char* act = lbl_803C5544;
    lbl_80404F1C = 0;
    lbl_80404F20 = 0;
    lbl_80404F24 = 0;
    lbl_80404F28 = 0;
    lbl_80404F2C = 0;
    fn_802AD1B4(F(char*, F(char*, act, 0xc), 0x10));
    float one = 1.0f;
    lbl_80404F34 = one;
    lbl_804063AC = t;
    lbl_804063C8 = 0;
    lbl_804063D4 = one / t;
    lbl_804063CC = one / t;
    fn_802A6700(act, 0x3e8000b, 0, 0x40, -1);
    fn_802B0D6C(F(char*, act, 0x174), 1, 1);
    lbl_804063BC = 7;
    lbl_804063C0 = 1;
    lbl_804063C4 = 0;
    lbl_804063B4 = 0;
    lbl_804063B8 = 0;
    lbl_80404F08 = fn_80293088(lbl_8034FF88, lbl_803D613C, 0, 0, 0, 0, 1, 0, -1);
    if (lbl_80404F08) fn_80294F1C(lbl_80404F08);
    lbl_80404F0C = Effect(lbl_8034FF94, &lbl_803C5798);
    if (lbl_80404F0C) {
        fn_80293654(lbl_80404F0C);
        fn_80294F1C(lbl_80404F0C);
    }
    lbl_80404F10 = Effect(lbl_8034FF94, &lbl_803C57A4);
    if (lbl_80404F10) {
        fn_80293654(lbl_80404F10);
        fn_80294F1C(lbl_80404F10);
    }
    lbl_804063E0 = 0;
    lbl_804063D8 = 0;
    lbl_804063DC = 0;
    lbl_80404F04 = Effect(lbl_8034FFAC, &lbl_803C578C);
    if (lbl_80404F04) fn_80294F1C(lbl_80404F04);

    lbl_80405BB4 = (fn_801CDF9C(&lbl_80405F88, 10.0f) + 70.0f) * lbl_80406F88;
    lbl_80405BB8 = lbl_80406F88 * 60.0f;
    if (lbl_804063D0) lbl_80405BB8 = -lbl_80405BB8;
    Mtx33 rx, ry, m;
    float a = lbl_80405BB4;
    float s = fn_8018D424(a), co = fn_8018D25C(a);
    rx.m[0] = one; rx.m[1] = 0.0f; rx.m[2] = 0.0f;
    rx.m[3] = 0.0f; rx.m[4] = co; rx.m[5] = s;
    rx.m[6] = 0.0f; rx.m[7] = -s; rx.m[8] = co;
    a = lbl_80405BB8;
    s = fn_8018D424(a);
    co = fn_8018D25C(a);
    ry.m[0] = co; ry.m[1] = 0.0f; ry.m[2] = -s;
    ry.m[3] = 0.0f; ry.m[4] = one; ry.m[5] = 0.0f;
    ry.m[6] = s; ry.m[7] = 0.0f; ry.m[8] = co;
    MulM(m, rx, ry);
    Vec3f d = lbl_803D6148 * m;
    lbl_803C578C = d;
    lbl_803C578C = lbl_803C578C * 1.2f;
    lbl_803C578C = lbl_803C578C + lbl_803C5710;
    lbl_803C578C.y += 0.5f;
    fn_8028C858(1);
    Vec3f amb = lbl_8034FFB8;
    fn_8028AB9C(&amb);
    LightDesc l;
    l.type = 5;
    l.f4 = 0;
    l.fc = 0;
    l.f8 = one;
    l.col = Vec3f(0.5f, 0.8f, 0.7f);
    lbl_804063A0 = fn_8028AD28(&l);
    l.col = Vec3f(0.6f, 0.6f, 0.4f);
    lbl_804063A4 = fn_8028AD28(&l);
    F(char*, lbl_803C5774, 0) = act;
    lbl_80404F44 = 1;
    F(unsigned, lbl_803C5774, 0x14) &= ~0x40000000;
    if (F(int, sv, 0x10) == 2) fn_80055FF4(o, F(int, sv, 0xc));
}
