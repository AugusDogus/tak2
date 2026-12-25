#include "port/types.h"
struct Ctl {
    S32 kind;
    F32 a, b;
    S32 blk;
    S32 pad;
    Ctl(int k, float x, float y);
};
struct Game {
    char pad[0x3d8];
    S32 players;
    char pad3dc[0x1bc8 - 0x3dc];
    F32 x, y, t;
    U32 a, b;
};
extern "C" {
extern GP(Game) gWorld;
void fn_802F8504(void);
void fn_802F8128(int, int, int, float);
void fn_8002E950(Ctl*, int, float, float);
int fn_802F8F3C(int, int, float, float, float, float, float, float, float, int, int, Ctl*);
int fn_8006E118(Game*, float, float, float, float, float);
int fn_8006E0C8(Game*);
}
inline Ctl::Ctl(int k, float x, float y) { blk = 0; fn_8002E950(this, k, x, y); }
// Apply the lighting/fog preset for a scene mode: fog colour/range in the globals (+0x1bc8..),
// then one or two controllers (single player only).
extern "C" void fn_8006DB70(int mode)
{
    fn_802F8504();
    gWorld->t = 0.0f;
    if (gWorld->players > 1) return;
    switch (mode) {
    case 0:
        return;
    case 1:
        fn_802F8128(0x15, 0xf, 0, 0.5f);
        gWorld->a = 0xf0707083;
        gWorld->b = 0x00707070;
        gWorld->y = 0.31f;
        gWorld->x = 0.15f;
        fn_802F8F3C(0, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new Ctl(1, 1.0f, 0.02f));
        fn_802F8F3C(1, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new Ctl(1, 0.8f, 0.015f));
        break;
    case 6:
        fn_802F8128(0x15, 0xf, 3, 0.5f);
        gWorld->a = 0x80808080;
        gWorld->b = 0x00808080;
        gWorld->y = 0.3f;
        gWorld->x = 0.25f;
        fn_802F8F3C(0, 0, 0.46f, 0.5f, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new Ctl(1, 0.75f, 0.02f));
        fn_802F8F3C(1, 0, 0.46f, 0.5f, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new Ctl(1, 0.6f, 0.015f));
        break;
    case 5:
        fn_802F8128(0x15, 0xf, 0, 0.5f);
        gWorld->a = 0x80303030;
        gWorld->b = 0x00808080;
        gWorld->y = 0.3f;
        gWorld->x = 0.2f;
        fn_802F8F3C(0, 1, 0.46f, 0.5f, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new Ctl(1, 0.75f, 0.02f));
        fn_802F8F3C(1, 1, 0.46f, 0.5f, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new Ctl(1, 0.6f, 0.015f));
        break;
    case 2:
        fn_802F8128(0x15, 0xf, 0, 0.85f);
        gWorld->a = 0xf0505050;
        gWorld->b = 0x20808080;
        fn_8006E118(gWorld, 0.0f, 0.0f, 0.15f, 0.3f, 2.0f);
        fn_802F8F3C(0, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new Ctl(1, 1.0f, 0.02f));
        fn_802F8F3C(1, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new Ctl(1, 0.8f, 0.015f));
        break;
    case 3:
        fn_802F8128(0x15, 0xf, 0, 0.85f);
        gWorld->a = 0x80502020;
        gWorld->b = 0x20707070;
        gWorld->y = 0.31f;
        gWorld->x = 0.15f;
        fn_802F8F3C(0, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new Ctl(1, 1.0f, 0.02f));
        fn_802F8F3C(1, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new Ctl(1, 0.8f, 0.015f));
        break;
    case 4:
        fn_802F8128(0x15, 0xf, 4, 0.5f);
        gWorld->a = 0x80808080;
        gWorld->b = 0x00808080;
        gWorld->y = 0.3f;
        gWorld->x = 0.15f;
        fn_802F8F3C(0, 1, 0.46f, 0.5f, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 0, new Ctl(0, 1.0f, 1.0f));
        break;
    }
    fn_8006E0C8(gWorld);
}
