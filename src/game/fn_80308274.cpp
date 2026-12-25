#include "port/types.h"
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
struct Cfg { S32 mode; char p4[0x44]; F32 lo, hi, scale; };
struct Cell { char p0[8]; F32 height; };
struct Grid { char p0[0x24]; S32 stride; char p28[4]; GP(char) data; };
struct Map {
    char p0[0x94];
    S32 cols;
    char p98[0x14];
    GP(Grid) grid;
    Cell* At(int x, int y) { return (Cell*)(grid->data + (x + y * cols) * grid->stride); }
};
struct Obj { char p0[0xd0]; F32 y; };
struct Vec2 { F32 x, y; };
extern "C" void fn_80308274(Map* p, int x, int y, Obj* e, Cfg* cfg, Vec2* out)
{
    float v = e->y + p->At(x, y)->height;
    float c;
    if (cfg->mode == 3)
        c = Clamp(v, cfg->lo, cfg->hi);
    else if (cfg->mode == 4)
        c = Clamp(-v, cfg->lo, cfg->hi);
    else if (cfg->mode == 5)
        c = Clamp(__builtin_fabsf(v), cfg->lo, cfg->hi);
    out->y = out->x = (c - cfg->lo) * cfg->scale;
}
