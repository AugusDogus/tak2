#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x90=0x91200000,a1+0x94=4,a1+0x98=3
struct Cell { char pad[0xd0]; F32 h; F32 v2; F32 v; F32 k; };
struct Grid { char pad[0x90]; GP(Cell) cells; S32 w; S32 h; char pad2[0x378 - 0x9c]; F32 damp; };
extern "C" {
extern F32 lbl_803D5278[];
extern F32 lbl_8038A0F0[];
extern F32 lbl_8038A0F4[];
}
static inline float Sample(Grid* g, int x, int y, float edge, float k, float& acc)
{
    if (x >= 0 && x < g->w && y >= 0 && y < g->h) {
        acc += k;
        return g->cells[y * g->w + x].h;
    }
    return edge;
}
extern "C" void fn_802E5BAC(Grid* g)
{
    float dt = lbl_803D5278[0];
    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) {
            Cell* c = &g->cells[y * g->w + x];
            float cnt = lbl_8038A0F0[0];
            float a = Sample(g, x - 2, y, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float b = Sample(g, x, y - 2, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float d = Sample(g, x + 2, y, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float e = Sample(g, x, y + 2, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float f = Sample(g, x - 1, y, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float h = Sample(g, x, y - 1, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float i = Sample(g, x + 1, y, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float j = Sample(g, x, y + 1, lbl_8038A0F0[0], lbl_8038A0F4[0], cnt);
            float sum = a + b + d + e + f + h + i + j;
            float v = c->v + (sum - cnt * c->h);
            v = v * g->damp;
            c->v = v;
            c->v2 = v * dt;
            c->v = v;
        }
    }
    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) {
            Cell* c = &g->cells[y * g->w + x];
            c->h = c->h + c->k * c->v * dt;
        }
    }
}
