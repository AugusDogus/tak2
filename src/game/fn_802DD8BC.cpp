#include "port/types.h"
struct Vec3f { F32 x, y, z; };
struct Stage { char d[0xe8]; };
struct Config {
    char pad0[0x60];
    F32 f60, f64;
    S32 rgba68[4];
    char pad78[8];
    S32 i80, i84;
    char pad88[8];
    S32 rgba90[4];
    Vec3f up;
    S32 iac, ib0, ib4, ib8;
    F32 fbc, fc0;
    char padc4[4];
    F32 fc8, fcc;
    char padd0[4];
    F32 fd4, fd8, fdc;
    char pade0[0x1d8 - 0xe0];
    Stage stages[6];
    S32 count;
};
extern "C" {
void* memset(void*, int, unsigned);
void WaterSurface__ResetLayer(void*, Stage*);
}
extern "C" void fn_802DD8BC(void* a, Config* o) {
    memset(o, 0, sizeof(Config));
    o->f60 = 1.0f;
    o->f64 = 1.0f;
    Vec3f* up = &o->up;
    up->x = 0.0f;
    up->y = 1.0f;
    up->z = 0.0f;
    o->iac = 100;
    o->ib0 = 100;
    o->ib4 = 100;
    o->ib8 = 100;
    o->fbc = 1.0f;
    o->fc0 = 100.0f;
    o->rgba68[0] = 255;
    o->rgba68[1] = 255;
    o->rgba68[2] = 255;
    o->rgba68[3] = 255;
    o->rgba90[0] = 255;
    o->rgba90[1] = 255;
    o->rgba90[2] = 255;
    o->rgba90[3] = 255;
    o->fc8 = 0.5f;
    o->fcc = 0.01f;
    o->fd4 = 10.0f;
    o->fd8 = 20.0f;
    o->fdc = 100.0f;
    o->i80 = 1;
    o->i84 = 1;
    for (int i = 0; i < 6; i++) WaterSurface__ResetLayer(a, &o->stages[i]);
}
