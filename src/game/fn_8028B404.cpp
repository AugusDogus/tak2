// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void ShadowMgr__RemoveLightFromAll(void *light);
void ShadowMgr__AddLightToAll(void *light);
extern S32 lbl_803D6280[];
typedef struct { S32 f0; S32 f4; S32 f8; } InArgs;
typedef struct {
    char pad_0[84];
    GP(void) light;
    S32 mode;
    char pad_5C[20];
    F32 dx;
    F32 dy;
    F32 dz;
    char pad_7C[16];
    S32 flag;
} LightD;
}
// Sets the target pose (position a, direction b) and switches the current pointer to the pose block.
extern "C" void SceneLights__SetDirectionalLight(void *a0, F32 *dir) {
    InArgs *a = (InArgs*)a0;
    S32 *base = lbl_803D6280;
    LightD *L = (LightD*)((char*)base - 92);
    void *old = L->light;
    void *newL = (void*)&base[-1];
    int f0 = a->f0;
    int f4 = a->f4;
    int f8 = a->f8;
    base[0] = f0;
    base[2] = f8;
    base[1] = f4;
    L->dx = dir[0];
    L->dy = dir[1];
    L->dz = dir[2];
    L->mode = 5;
    L->flag = 1;
    L->light = newL;
    if (old == newL)
        return;
    if (old != 0)
        ShadowMgr__RemoveLightFromAll(old);
    {
        void *new2 = L->light;
        if (new2 != 0)
            ShadowMgr__AddLightToAll(new2);
    }
}
