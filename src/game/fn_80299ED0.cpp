#include "port/types.h"
struct Fade {
    S32 x0;
    U32 flags;                      // +0x04: 0..2 wipe kind, 0x40 invert alpha, 0x100 skip first step, 0x200 opaque
    F32 duration;                      // +0x08
    F32 elapsed;                       // +0x0c
    unsigned char from[4];               // +0x10
    unsigned char to[4];                 // +0x14
    S32 x18;
    GP(S32) corners;                        // +0x1c four corner colours
    S32 last;                            // +0x20 tick of the previous update
    S32 gameTime;                        // +0x24 step with the game clock
};
struct Fades { char pad[0x70]; S32 count; Fade fade[1]; };
struct Clock { char pad[0x1c]; F32 dt; };
extern "C" {
extern Fades lbl_803D6BE0;
extern Clock lbl_803D525C;
extern const S32 lbl_80383D5C[4];        // {1, 1, 1, 1}
int fn_801BC6C4(void);                   // milliseconds
void fn_802999C0(Fade*);                 // fade finished
}
static inline float Clamp01(float t)
{
    if (t <= 0.0f) t = 0.0f;
    if (t >= 1.0f) t = 1.0f;
    return t;
}
// Step the screen fades: blend from -> to over the duration; wipes run two half passes that
// colour two corners each.
extern "C" void fn_80299ED0(void)
{
    for (int i = 0; i < lbl_803D6BE0.count; i++) {
        Fade* f = &lbl_803D6BE0.fade[i];
        if (f->duration == 0.0f) continue;
        int now = fn_801BC6C4();
        unsigned ticks = now - f->last;
        f->last = now;
        float dt = (float)ticks * 0.001f;
        if (f->gameTime) {
            dt = lbl_803D525C.dt;
            if (dt == 0.0f) return;
        }
        if (f->flags & 0x100) {
            f->flags &= ~0x100;
            dt = 0.0f;
        }
        f->elapsed += dt;
        int passes = 1;
        float dur = f->duration;
        if (f->flags & 7) {
            dur *= 0.5f;
            passes = 2;
        }
        for (int p = 0; p < passes; p++) {
            float t = f->elapsed / dur;
            if (p == 1) t -= 1.0f;
            t = Clamp01(t);
            unsigned char col[4];
            col[0] = f->from[0] + (int)(t * (float)(f->to[0] - f->from[0]));
            col[1] = f->from[1] + (int)(t * (float)(f->to[1] - f->from[1]));
            col[2] = f->from[2] + (int)(t * (float)(f->to[2] - f->from[2]));
            unsigned char a = (int)(t * 255.0f);
            if (f->flags & 0x40) a = 0xff - a;
            if (f->flags & 0x200) a = 0xff;
            int use[4];
            use[0] = lbl_80383D5C[0];
            use[1] = lbl_80383D5C[1];
            use[2] = lbl_80383D5C[2];
            use[3] = lbl_80383D5C[3];
            switch (f->flags & 7) {
            case 1:
                if (p == 0) { use[3] = 0; use[2] = 0; }
                else { use[1] = 0; use[0] = 0; }
                break;
            case 2:
                if (p == 0) { use[1] = 0; use[0] = 0; }
                else { use[3] = 0; use[2] = 0; }
                break;
            case 3:
                if (p == 0) { use[2] = 0; use[1] = 0; }
                else { use[3] = 0; use[0] = 0; }
                break;
            case 4:
                if (p == 0) { use[3] = 0; use[0] = 0; }
                else { use[2] = 0; use[1] = 0; }
                break;
            }
            col[3] = a;
            for (int k = 0; k < 4; k++)
                if (use[k]) f->corners[k] = *(S32*)col;
        }
        if (!(f->elapsed < f->duration)) fn_802999C0(f);
    }
}
