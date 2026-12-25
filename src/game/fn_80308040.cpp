// ppcdiff-run: --sane PPC_ARGS=a2=1,a3=2 PPC_POKE=a1+0x94=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0,a3=0 PPC_POKE=a1+0x94=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a2=1,a3=1 PPC_POKE=a1+0x94=2
#include "port/types.h"
#include "math/vec.h"
struct Cell {
    char p0[8];
    GP(Vec3f) normal;        // +8
    char pc[0xc4 - 0xc];
    Vec3f eye;               // +0xc4
    char pd0[0xe0 - 0xd0];
};
struct Grid { char p0[0x90]; GP(Cell) cells; S32 cols; Cell* At(int x, int y) { return &cells[x + y * cols]; } };
struct View { char p0[0x54]; Vec3f dir; };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Reflect(const Vec3f& n, const Vec3f& v) { return n * (2.0f * Dot(n, v)) - v; }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
// Specular highlight of a water cell: the view direction is reflected about the cell normal and weighted by the
// cell's eye vector; 2 * (s^2 - 0.75) clamped to [0, 1] goes to both texture coordinates.
extern "C" void fn_80308040(Grid* w, int ix, int iz, void* unused, View* v, F32* out)
{
    Cell* cell = w->At(ix, iz);
    float s = Dot(Reflect(*cell->normal, v->dir), cell->eye);
    out[1] = out[0] = Clamp((s * s - 0.75f) * 2.0f, 0.0f, 1.0f);
}
