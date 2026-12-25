#include "port/types.h"
struct V3 { S32 x, y, z; };
struct Tab { char pad[0x24]; S32 stride; S32 p28; GP(char) data; char pad2[8]; S32 off; };
struct Grid { char pad[0x94]; S32 w; S32 h; char pad2[0x10]; GP(Tab) tab; };
struct Cell { char pad[0x48]; U32 flags; V3 pos; char pad2[0x84]; F32 r; };
struct Req { U32 mask; S32 a; V3 pos; F32 r; S32 off; S32 b; };
extern "C" {
extern const F32 lbl_8038A050[];
Cell* fn_80308024(Grid*, int, int);
}
extern "C" int WaterMesh__TryGetCell(Grid* g, int x, int y, Req* q)
{
    if (x < 0 || x >= g->w || y < 0 || y >= g->h)
        return 0;
    Cell* c = fn_80308024(g, x, y);
    if (q->mask & 1) {
        if (q->a == 0) {
            c->flags &= ~1;
        } else {
            c->flags |= 1;
            c->r = lbl_8038A050[0];
        }
    }
    if (q->mask & 2) {
        c->pos = q->pos;
        Tab* t = g->tab;
        int i = (x + y * g->w) * t->stride;
        *(V3*)(t->data + i) = c->pos;
    }
    if (q->mask & 4)
        c->r = q->r * q->r;
    if (q->mask & 8) {
        Tab* t = g->tab;
        *(S32*)(t->data + ((x + y * g->w) * t->stride + t->off)) = q->off;
    }
    if (q->mask & 0x10) {
        if (q->b)
            c->flags |= 2;
        else
            c->flags &= ~2;
    }
    return 1;
}
