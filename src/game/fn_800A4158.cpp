#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a3=1,a4=10
// ppcdiff-run: --sane PPC_ARGS=a3=0,a4=19
// ppcdiff-run: --sane PPC_ARGS=a3=2,a4=3 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ARGS=a3=2,a4=0
// ppcdiff-run: --sane PPC_ARGS=a3=1,a4=12 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a3=1,a4=6
// ppcdiff-plain: off the sample count (a4) and table row (a3) are random; the runs set them
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803C6E88[];               // arc-length tables, 20 floats per row
float fn_8018CF54(float);                // sqrt
void fn_801C9980(void*, Vec3f*, int, float);     // curve point; out a2=3
}
// Build the arc-length table `row` of a curve with n samples: the curve is measured in nine steps of 1/9; entry j
// (1..n) is the curve parameter at which j/n of the length has been covered (linear within a step), entry 0 is 0.
extern "C" void fn_800A4158(void* unused, char* curve, int row, int n)
{
    float len[11];
    PORT_TEMP0(Vec3f, pt);
    float px = F(F32, curve, 0), py = F(F32, curve, 4), pz = F(F32, curve, 8);
    len[0] = 0.0f;
    for (int i = 1; i <= 9; i++) {
        fn_801C9980(curve, &pt, 0, (float)i * 0.1111111119389534f);
        float dx = pt.x - px, dy = pt.y - py, dz = pt.z - pz;
        len[i] = len[i - 1] + fn_8018CF54(dx * dx + dy * dy + dz * dz);
        px = pt.x; py = pt.y; pz = pt.z;
    }
    len[10] = px;                        // the original reads one past the array here: the last point's x
    float step = len[9] / (float)n;
    F32* out = lbl_803C6E88 + row * 20;
    out[0] = 0.0f;
    int seg = 1;
    float base = 0.0f;
    float s = step;
    for (int j = 0; j < n; j++) {
        if (seg <= 9 && !OLe(s, len[seg])) {
            do {
                seg++;
                base += 0.1111111119389534f;
            } while (seg <= 9 && OGt(s, len[seg]));
        }
        float a = len[seg - 1];
        out[j + 1] = ((s - a) / (len[seg] - a)) * 0.1111111119389534f + base;
        s += step;
    }
}
