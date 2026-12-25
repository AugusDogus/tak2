#include "port/types.h"
struct Color { U8 r, g, b, a; };
struct Fade {
    S32 id;
    S32 flags;                           // +0x04: 0..4 wipe kind, 0x40 invert alpha, 0x100 skip first step, 0x200 opaque
    F32 speed;                           // +0x08 duration
    F32 t;                               // +0x0c elapsed
    Color from;                          // +0x10
    Color to;                            // +0x14
    S32 sprite;
    GP(Color) colors;                    // +0x1c four corner colours
    S32 start;                           // +0x20 tick of the previous update
    S32 gameTime;                        // +0x24 step with the game clock
};
struct Fades { char pad[0x70]; S32 n; Fade e[5]; };
struct Clock { char pad[0x1c]; F32 dt; };
extern "C" {
extern Fades lbl_803D6BE0;
extern Clock lbl_803D525C;
int fn_801BC6C4(void);                   // milliseconds
void fn_802999C0(Fade*);                 // fade finished
}
static inline float Max(float a, float b)
{
    if (!(a <= b)) return a;
    return b;
}
static inline float Min(float a, float b)
{
    if (!(a >= b)) return a;
    return b;
}
// Step the screen fades: blend from -> to over the duration; wipes run two half passes that
// colour two corners each.
extern "C" void fn_80299ED0(void)
{
    Fades* g = &lbl_803D6BE0;
    for (int i = 0; i < lbl_803D6BE0.n; i++) {
        Fade* f = &g->e[i];
        if (f->speed == 0.0f) continue;
        int now = fn_801BC6C4();
        U32 ticks = now - f->start;
        f->start = now;
        float dt = (float)ticks * 0.001f;
        if (f->gameTime) {
            dt = lbl_803D525C.dt;
            if (dt == 0.0f) return;
        }
        if (f->flags & 0x100) {
            f->flags &= ~0x100;
            dt = 0.0f;
        }
        f->t += dt;
        int passes = 1;
        float len = f->speed;
        if (f->flags & 7) {
            len *= 0.5f;
            passes = 2;
        }
        for (int p = 0; p < passes; p++) {
            float t = f->t / len;
            if (p == 1) t -= 1.0f;
            t = Max(t, 0.0f);
            t = Min(t, 1.0f);
            Color c;
            c.r = f->from.r + (int)(t * (float)(f->to.r - f->from.r));
            c.g = f->from.g + (int)(t * (float)(f->to.g - f->from.g));
            c.b = f->from.b + (int)(t * (float)(f->to.b - f->from.b));
            U8 a = (U8)(int)(t * 255.0f);
            if (f->flags & 0x40) a = 0xff - a;
            if (f->flags & 0x200) a = 0xff;
            int use[4] = { 1, 1, 1, 1 };
            switch (f->flags & 7) {
            case 1:
                if (p == 0) use[2] = use[3] = 0;
                else use[0] = use[1] = 0;
                break;
            case 2:
                if (p == 0) use[0] = use[1] = 0;
                else use[2] = use[3] = 0;
                break;
            case 4:
                if (p == 0) use[0] = use[3] = 0;
                else use[1] = use[2] = 0;
                break;
            case 3:
                if (p == 0) use[1] = use[2] = 0;
                else use[0] = use[3] = 0;
                break;
            }
            c.a = a;
            for (int k = 0; k < 4; k++)
                if (use[k]) f->colors[k] = c;
        }
        if (!(f->t < f->speed)) fn_802999C0(f);
    }
}
