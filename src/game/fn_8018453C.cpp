// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
static inline Vec3f& At(Vec3f* v, int i) { return v[i]; }
struct Overlay { char p0[0x20]; Vec3f pivot; };
// Builds a screen-space quad for the overlay object (o) from a 512 x 448 pixel rectangle: the four corners in normalised
// coordinates (left/top shifted by h * flip) turned about the pivot by m, and texture coordinates with u starting at flip.
extern "C" void fn_8018453C(Overlay* o, Mtx33* m, Vec3f* v, F32* t, float x, float y, float w, float h, float flip)
{
    float x0 = x * 0.001953125f;
    float x1 = (x + w) * 0.001953125f;
    float y0 = (h * flip + y) * 0.0022321429569274187f;
    float y1 = (y + h) * 0.0022321429569274187f;
    At(v, 0).Set(x0, y0, 0.0f);
    At(v, 1).Set(x1, y0, 0.0f);
    At(v, 2).Set(x1, y1, 0.0f);
    At(v, 3).Set(x0, y1, 0.0f);
    t[0] = flip; t[1] = 0.0f;
    t[2] = flip; t[3] = 1.0f;
    t[4] = 1.0f; t[5] = 1.0f;
    t[6] = 1.0f; t[7] = 0.0f;
    for (int i = 0; i < 4; i++) v[i] = (v[i] - o->pivot) * *m + o->pivot;
}
