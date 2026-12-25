#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x90=0x91200000,a1+0x94=4,a1+0x98=3
extern "C" F32 lbl_803D5278[];
struct Cell { char pad[0xd0]; F32 h; F32 step; F32 vel; F32 k; };
struct Water {
    float Height(int x, int y, float& n)
    {
        if (x < 0 || x >= w || y < 0 || y >= h) return 0.0f;
        n += 1.0f;
        return cells[x + y * w].h;
    }
    char pad[0x90]; GP(Cell) cells; S32 w, h; char pad9c[0x378 - 0x9c]; F32 damp;
};
extern "C" void fn_802E5BAC(Water* g)
{
    float dt = lbl_803D5278[0];
    int x, y;
    for (y = 0; y < g->h; y++) {
        for (x = 0; x < g->w; x++) {
            Cell* c = &g->cells[x + y * g->w];
            float n = 0.0f;
            float a0 = g->Height(x - 2, y, n);
            float a1 = g->Height(x, y - 2, n);
            float a2 = g->Height(x + 2, y, n);
            float a3 = g->Height(x, y + 2, n);
            float a4 = g->Height(x - 1, y, n);
            float a5 = g->Height(x, y - 1, n);
            float a6 = g->Height(x + 1, y, n);
            float a7 = g->Height(x, y + 1, n);
            c->vel += a0 + a1 + a2 + a3 + a4 + a5 + a6 + a7 - n * c->h;
            c->vel *= g->damp;
            c->step = c->vel * dt;
        }
    }
    for (y = 0; y < g->h; y++) {
        for (x = 0; x < g->w; x++) {
            Cell* c = &g->cells[x + y * g->w];
            c->h += c->k * c->vel * dt;
        }
    }
}
