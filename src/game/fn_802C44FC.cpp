#include "port/types.h"
struct Item;
struct Array {
    GP(GP(Item)) data;
    S32 count, cap, grow, clear, f14;
    Array(int c, int g, int z = 0)
    {
        data = new GP(Item)[c];
        count = z;
        cap = c;
        grow = g;
        clear = z;
        f14 = z;
    }
};
struct ArrayRef {
    GP(Array) a;
    S32 owns;
    ArrayRef(int c, int g, int o) { a = new Array(c, g); owns = o; }
};
static inline float Max(float a, float b)
{
    if (!(a <= b)) return a;
    return b;
}
struct Rect {
    F32 x0, y0, x1, y1;
    void Set(float ax, float ay, float bx, float by)
    {
        x0 = ax;
        y0 = ay;
        x1 = bx;
        y1 = by;
        if (!(x0 <= x1)) {
            float t = x1;
            x1 = x0;
            x0 = t;
        }
        if (!(y0 <= y1)) {
            float t = y1;
            y1 = y0;
            y0 = t;
        }
    }
    float W() const { return x1 - x0; }
    float H() const { return y1 - y0; }
};
struct Grid {
    Rect r;
    F32 cell, inv;
    S32 nx, ny;
    ArrayRef list;
    S32 z[6];
    Grid(const Rect& b, float c, int max) : list(8, 8, 1)
    {
        r.Set(b.x0, b.y0, b.x1, b.y1);
        float w = r.W();
        float h = r.H();
        inv = 1.0f / c;
        cell = c;
        nx = (int)(w * inv) + 1;
        ny = (int)(h * inv) + 1;
        if (nx > max || ny > max) {
            float s = 1.0f / (float)max;
            cell = Max(w * s, h * s);
            inv = 1.0f / cell;
            nx = (int)(w * inv) + 1;
            ny = (int)(h * inv) + 1;
        }
        z[1] = 0;
        z[2] = 0;
        z[3] = 0;
        z[4] = 0;
        z[5] = 0;
        z[0] = 0;
    }
};
inline void* operator new(unsigned, void* p) { return p; }
// Constructor.
extern "C" Grid* fn_802C44FC(void* o, const Rect& r, float cell, int max) { return new (o) Grid(r, cell, max); }
