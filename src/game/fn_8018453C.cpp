// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
// Builds a screen-space quad for the overlay object (o; origin at +0x20) from a 512 x 448 pixel rectangle (x, y,
// w, h): the four corners in normalised coordinates (y shifted by h * flip) turned about the origin by the matrix
// m, and texture coordinates with u mirrored by `flip` (0 or 1).
extern "C" void fn_8018453C(char* o, F32* m, Vec3f* v, F32* uv, float x, float y, float w, float h, float flip)
{
    float x1 = (x + w) * 0.001953125f;
    float x0 = x * 0.001953125f;
    float y0 = (h * flip + y) * 0.0022321429569274187f;
    float y1 = (y + h) * 0.0022321429569274187f;
    v[0].x = x0; v[0].y = y0; v[0].z = 0.0f;
    v[1].x = x1; v[1].y = y0; v[1].z = 0.0f;
    v[2].x = x1; v[2].y = y1; v[2].z = 0.0f;
    v[3].x = x0; v[3].y = y1; v[3].z = 0.0f;
    uv[0] = flip; uv[1] = 0.0f;
    uv[2] = flip; uv[3] = 1.0f;
    uv[4] = 1.0f; uv[5] = 1.0f;
    uv[6] = 1.0f; uv[7] = 0.0f;
    for (int i = 0; i < 4; i++) {
        float dx = v[i].x - F(F32, o, 0x20), dy = v[i].y - F(F32, o, 0x24), dz = v[i].z - F(F32, o, 0x28);
        float rx = dz * m[6] + (dx * m[0] + dy * m[3]);
        float ry = dz * m[7] + (dx * m[1] + dy * m[4]);
        float rz = dz * m[8] + (dx * m[2] + dy * m[5]);
        v[i].x = rx + F(F32, o, 0x20);
        v[i].y = ry + F(F32, o, 0x24);
        v[i].z = rz + F(F32, o, 0x28);
    }
}
