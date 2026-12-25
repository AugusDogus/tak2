// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=4,a1+0x27dc=4
// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=3,a1+0x27dc=4,a1+0x27e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=5,a1+0x27dc=0
// ppcdiff-run: --sane PPC_POKE=a1+0x5f0=0,a1+0x27dc=2
// ppcdiff-plain: off the direction count +0x5f0 is random
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
}
struct Tuning { char p0[0x54]; F32 maxSlope, minSlope; char p5c[4]; F32 hardFallSpeed; };
struct Config {                          // embedded at +0x128
    GP(Tuning) t;
    char p4[0x4c4];
    S32 numDirs;
    char p4cc[4];
    F32 f4d0;
};
struct Player { char p0[0x2d4]; F32 gravity; };
struct State {
    GP(Player) pl;
    char p4[0x124];
    Config cfg;
    char p5fc[0x14d0 - 0x5fc];
    char c14d0[0x138];
    char c1608[0x7dc];
    char c1de4[0x9f0];
    F32 cosMax, cosMin;
    S32 numDirs;
    GP(Vec2f) dirs;
    char p27e4[0x178];
    F32 f295c;
};
extern "C" {
void fn_8011512C(Player*, const char*, float, int);
void fn_8013E61C(char*);
void fn_80140C1C(Config*);
void fn_8015CA20(char* p);
void fn_801609F4(char* p);
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
// Re-reads the tuning of the player state block (s; owner at +0): refreshes the config (+0x128), publishes its
// +0x60 on the owner, caches the cosines of the two slope limits (+0x54, +0x58 degrees -> +0x27d4, +0x27d8),
// rebuilds the table of probe directions (+0x27e0: sin / cos pairs around the circle) when the count (+0x5f0)
// changed, refreshes three sub-states and derives +0x295c = owner gravity (+0x2d4) / +0x5f8.
extern "C" void fn_80130564(State* s)
{
    Config* c = &s->cfg;
    fn_80140C1C(c);
    fn_8011512C(s->pl, "hardFallSpeed", s->cfg.t->hardFallSpeed, 0);
    s->cosMax = fn_8018D25C(s->cfg.t->maxSlope * lbl_80406F88);
    s->cosMin = fn_8018D25C(s->cfg.t->minSlope * lbl_80406F88);
    if (s->numDirs != c->numDirs) {
        s->numDirs = c->numDirs;
        delete[] s->dirs;
        s->dirs = new Vec2f[s->numDirs];
        for (int i = 0; i < s->numDirs; i++) {
            float a = (float)i * lbl_80406F6C / (float)s->numDirs;
            s->dirs[i].x = fn_8018D424(a);
            s->dirs[i].y = fn_8018D25C(a);
        }
    }
    fn_8013E61C(s->c14d0);
    fn_801609F4(s->c1608);
    fn_8015CA20(s->c1de4);
    s->f295c = s->pl->gravity / s->cfg.f4d0;
}
