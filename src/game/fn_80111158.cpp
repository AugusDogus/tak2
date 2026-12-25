#include "port/types.h"
#include "math/vec.h"
struct Powers;
extern "C" void fn_8011BC54(Powers*, int, U32, float);   // end a power
struct Power { F32 time; U32 flags; S32 x; };
struct Powers {                          // the player's power set
    char p0[0x18]; Power slots[33]; char p1a4[0xc]; S32 sel; char p1b4[4]; S32 cur;
    // power `id` is running: selected in one of the two slots or its timer still positive
    int Running(int id) { int r = 0; if (sel == id || cur == id || !(slots[id].time <= 0.0f)) r = 1; return r; }
    void Use(int id, float amount) { fn_8011BC54(this, id, 0, amount); }
    void UseUp(int id) { fn_8011BC54(this, id, 0, slots[id].time); }
};
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x5bf8 - 0x40];
    GP(Powers) powers;
};
extern "C" {
int Sfx_Play3DAtPos(const char*, Vec3f*, int);           // sound at position
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
// End every running transformation / juju power of the player (ids 9..12, 14, 23..27); with `show`, play the
// "power lost" effect and sound when at least one was running.
extern "C" void fn_80111158(Player* p, int show)
{
    int any = 0;
    if (p->powers->Running(9)) { fn_8011BC54(p->powers, 9, 0, 1.0f); any = 1; }
    if (p->powers->Running(10)) { fn_8011BC54(p->powers, 10, 0, 1.0f); any = 1; }
    if (p->powers->Running(11)) { fn_8011BC54(p->powers, 11, 0, 1.0f); any = 1; }
    if (p->powers->Running(12)) { fn_8011BC54(p->powers, 12, 0, 1.0f); any = 1; }
    if (p->powers->Running(14)) { fn_8011BC54(p->powers, 14, 0, 1.0f); any = 1; }
    if (p->powers->Running(23)) { fn_8011BC54(p->powers, 23, 0, 1.0f); any = 1; }
    if (p->powers->Running(24)) { fn_8011BC54(p->powers, 24, 0, 1.0f); any = 1; }
    if (p->powers->Running(25)) { fn_8011BC54(p->powers, 25, 0, 1.0f); any = 1; }
    if (p->powers->Running(26)) { fn_8011BC54(p->powers, 26, 0, 1.0f); any = 1; }
    if (p->powers->Running(27)) { p->powers->Use(27, 1.0f); any = 1; }
    if (show && any) {
        ParticleEffect_Spawn("transform", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx_Play3DAtPos("transform", &p->pos, 0);
    }
}
