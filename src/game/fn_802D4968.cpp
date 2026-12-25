#include "port/types.h"
#include "game/vtab.h"
struct Vec3 { F32 x, y, z; Vec3() {} float X() const { return x; } float Y() const { return y; } };
struct M4 { F32 m[4][4]; M4() {} };
struct Widget {
    char pad[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS3(i)
    virtual void Corners(const M4* m, Vec3* out);
    VS1(j)
    virtual M4 WorldMatrix();
};
// Bounding rectangle of the four transformed corners.
extern "C" void fn_802D4968(Widget* o, F32* minx, F32* miny, F32* maxx, F32* maxy)
{
    M4 m = o->WorldMatrix();
    Vec3 c[4];
    o->Corners(&m, c);
    *minx = *maxx = c[0].x;
    *miny = *maxy = c[0].y;
    for (int i = 1; i < 4; i++) {
        if (!(*minx <= c[i].X())) *minx = c[i].X();
        if (!(*miny <= c[i].Y())) *miny = c[i].Y();
        if (!(*maxx >= c[i].X())) *maxx = c[i].X();
        if (!(*maxy >= c[i].Y())) *maxy = c[i].Y();
    }
}
