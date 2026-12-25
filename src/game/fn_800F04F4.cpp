#include "port/types.h"
struct LevelRow { S32 id; GP(char) dir; char pad8[0x20 - 8]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Options { char pad[0xf0]; S32 split; };
extern "C" LevelRow gLevels[];
extern "C" GP(World) gWorld;
extern "C" GP(Options) gGame;
struct Text {
    char pad[0x1ec];
    Text() asm("CTextItem_ctor");
    void Destroy(int) asm("CTextItem_dtor");
    ~Text() { Destroy(2); }
    int Init() asm("fn_802D6DF4");
    int Clear() asm("fn_802D7078");
    int Copy(const Text& o) asm("fn_80181284");
    Text& operator=(const Text& o) { Copy(o); return *this; }
};
struct Marker {
    F32 x, y, w, h, u, v;
    S32 flip;
    F32 f1c, f20;
    GP(void) q0;
    GP(void) q1;
    GP(void) q2;
    Text label;
};
static inline bool TwoMarkers(Options* o) {
    U32 f = gLevels[gWorld->level->cur].flags;
    bool r = false;
    if ((f & 0x10) || (o->split && (f & 0x40))) r = true;
    return r;
}
struct Hud {
    S32 count;
    Marker m[3];
    GP(void) quads[2][4];
    Text a, b;
    S32 fA50[2];
    S32 fA58[2];
    Hud() {}
    ~Hud();
};
inline void* operator new(unsigned, void* p) { return p; }
extern "C" Hud* fn_800F04F4(Hud* h) {
    new (h) Hud;
    int n = 3;
    if (TwoMarkers(gGame)) n = 2;
    h->count = 0;
    if (gLevels[gWorld->level->cur].flags & 0x2000) {
        h->m[0].x = 30.0f;
        h->m[0].y = 380.0f;
    } else {
        h->m[0].x = 10.0f;
        h->m[0].y = 20.0f;
    }
    h->m[0].w = 128.0f;
    h->m[0].h = 32.0f;
    h->m[0].u = 0.0859375f;
    h->m[0].v = 0.9140625f;
    h->m[0].flip = 0;
    h->m[0].f1c = 0.0f;
    h->m[0].f20 = 0.0f;
    h->m[0].q0 = 0;
    h->m[0].q1 = 0;
    h->m[0].q2 = 0;
    h->m[0].label.Init();
    if (n == 2) {
        if (gLevels[gWorld->level->cur].flags & 0x2000) {
            h->m[1] = h->m[0];
            h->m[1].x = 290.0f;
        } else if (gWorld->level->cur == 0x1d) {
            h->m[1] = h->m[0];
            h->m[1].x = 320.0f;
        } else {
            h->m[1] = h->m[0];
            h->m[1].y = 260.0f;
        }
    } else {
        h->m[1] = h->m[0];
        h->m[1].x = 512.0f - h->m[1].x;
        h->m[1].flip = 1;
        h->m[2] = h->m[1];
        h->m[2].y += h->m[2].h + 8.0f;
    }
    if (gWorld->level->cur == 0x18) {
        for (int i = 0; i < 2; i++) {
            for (int k = 0; k < 4; k++) h->quads[i][k] = 0;
            h->fA50[i] = 0;
            h->fA58[i] = 0;
        }
    }
    h->a.Init();
    h->b.Init();
    return h;
}
