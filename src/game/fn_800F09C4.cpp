#include "port/types.h"
struct LevelRow { S32 id; GP(char) dir; char pad8[0x20 - 8]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Options { char pad[0xf0]; S32 split; };
extern "C" LevelRow gLevels[];
extern "C" GP(World) gWorld;
extern "C" GP(Options) gGame;
extern "C" int EffectHandle__Release(void*);                 // free a screen quad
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
    Hud();
    ~Hud();
};
inline Hud::~Hud() {
    int n = 3;
    if (TwoMarkers(gGame)) n = 2;
    if (gWorld->level->cur == 0x24) n = 1;
    for (int i = 0; i < n; i++) {
        EffectHandle__Release(m[i].q0);
        EffectHandle__Release(m[i].q1);
        EffectHandle__Release(m[i].q2);
        m[i].q0 = 0;
        m[i].q1 = 0;
        m[i].q2 = 0;
        m[i].label.Clear();
    }
    if (gWorld->level->cur == 0x18) {
        for (int i = 0; i < 2; i++) {
            for (int k = 0; k < 4; k++) {
                if (quads[i][k]) {
                    EffectHandle__Release(quads[i][k]);
                    quads[i][k] = 0;
                }
            }
        }
    }
    a.Clear();
    b.Clear();
}
extern "C" void fn_800F09C4(Hud* h, int flags) {
    h->~Hud();
    if (flags & 1) delete (char*)h;
}
