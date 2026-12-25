#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803D5278[];
extern GP(char) gGame;
extern GP(char) gSound;
float fn_8025BC04(char*);
float fn_8025BB94(char*);
int Audio__SetMasterMusicVolume(char*, float);
int Audio__SetMasterSfxVolume(char*, float);
}
struct Game { char pad[0x3904]; U32 flags; F32 x; F32 y; };
// Animate the two volume fades (bits 0/3 fading down to x/y of full, then bits 2/5 back up) (owns its literals).
extern "C" void fn_8006D948(Game* g)
{
    if (g->flags == 0) return;
    float rate = lbl_803D5278[0];
    if (rate == 0.0f) return;
    float d, s, v, lim;
    if (g->flags & 0x1) {
        s = F(float, gGame, 0x140);
        d = (1.0f - g->x) * s * 2.0f;
        v = fn_8025BC04(gSound) - d * rate;
        lim = g->x * s;
        if (!(v > lim)) {
            v = lim;
            g->flags = (g->flags & ~1) | 2;
        }
        Audio__SetMasterMusicVolume(gSound, v);
    }
    if (g->flags & 0x8) {
        s = F(float, gGame, 0x13c);
        d = (1.0f - g->y) * s * 2.0f;
        v = fn_8025BB94(gSound) - d * rate;
        lim = g->y * s;
        if (!(v > lim)) {
            v = lim;
            g->flags = (g->flags & ~8) | 0x10;
        }
        Audio__SetMasterSfxVolume(gSound, v);
    }
    if ((g->flags & 0x1b) && F(int, gSound, 0x14c) == 0) {
        if (g->flags & 0x3) g->flags = (g->flags & ~3) | 4;
        if (g->flags & 0x18) g->flags = (g->flags & ~0x18) | 0x20;
    }
    if (g->flags & 0x4) {
        s = F(float, gGame, 0x140);
        d = (1.0f - g->x) * s * 2.0f;
        v = d * rate + fn_8025BC04(gSound);
        if (!(v < s)) {
            v = s;
            g->flags &= ~4;
        }
        Audio__SetMasterMusicVolume(gSound, v);
    }
    if (g->flags & 0x20) {
        s = F(float, gGame, 0x13c);
        d = (1.0f - g->y) * s * 2.0f;
        v = d * rate + fn_8025BB94(gSound);
        if (!(v < s)) {
            v = s;
            g->flags &= ~0x20;
        }
        Audio__SetMasterSfxVolume(gSound, v);
    }
}
