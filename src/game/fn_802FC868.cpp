#include "port/types.h"
struct Grid {
    char pad[0x3d4];
    S32 n;
    char pad2[0x3ec - 0x3d8];
    GP(F32) height;     // +0x3ec
    GP(F32) vel;        // +0x3f0
    GP(F32) step;       // +0x3f4
    GP(F32) scale;      // +0x3f8
    F32 damp;           // +0x3fc
};
extern "C" float fn_802FC7E4(Grid*, int, int, F32*);  // out a4=1
extern "C" void fn_802FC868(Grid* o, float dt)
{
    int i, j;
    int k = 0;
    for (j = 0; j < o->n; j++) {
        for (i = 0; i < o->n; i++) {
            F32 cnt = 0.0f;
            float sum = fn_802FC7E4(o, i - 2, j, &cnt)
                      + fn_802FC7E4(o, i, j - 2, &cnt)
                      + fn_802FC7E4(o, i + 2, j, &cnt)
                      + fn_802FC7E4(o, i, j + 2, &cnt)
                      + fn_802FC7E4(o, i - 1, j, &cnt)
                      + fn_802FC7E4(o, i, j - 1, &cnt)
                      + fn_802FC7E4(o, i + 1, j, &cnt)
                      + fn_802FC7E4(o, i, j + 1, &cnt);
            o->vel[k] += sum - cnt * o->height[k];
            o->vel[k] *= o->damp;
            o->step[k] = o->vel[k] * dt;
            k++;
        }
    }
    k = 0;
    for (j = 0; j < o->n; j++) {
        for (i = 0; i < o->n; i++) {
            o->height[k] += o->scale[k] * o->vel[k] * dt;
            k++;
        }
    }
}
