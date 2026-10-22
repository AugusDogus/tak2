#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct Q4 { V3 p[4]; S32 pad[4]; };
struct Base { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS3(i) virtual void S66(Q4*, Q4*); VS1(j) virtual Q4 S68(); };
extern "C" void fn_802D4968(Base* o, F32* minx, F32* miny, F32* maxx, F32* maxy)
{
    Q4 a = o->S68();
    Q4 b;
    o->S66(&a, &b);
    *maxx = b.p[0].x;
    *minx = b.p[0].x;
    *maxy = b.p[0].y;
    *miny = b.p[0].y;
    for (int i = 1; i < 4; i++) {
        V3* p = &b.p[i];
        if (!(*minx <= p->x))
            *minx = p->x;
        if (!(*miny <= p->y))
            *miny = p->y;
        if (!(*maxx >= p->x))
            *maxx = p->x;
        if (!(*maxy >= p->y))
            *maxy = p->y;
    }
}
