// ppcdiff-run: --sane PPC_ARGS=a3=1,a4=10
// ppcdiff-run: --sane PPC_ARGS=a3=0,a4=19
// ppcdiff-run: --sane PPC_ARGS=a3=2,a4=3 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ARGS=a3=2,a4=0
// ppcdiff-run: --sane PPC_ARGS=a3=1,a4=12 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a3=1,a4=6
// ppcdiff-plain: off the sample count (a4) and table row (a3) are random; the runs set them
#include "port/types.h"
#include "math/vec.h"
struct Curve { Vec3f p[4]; };
extern "C" {
extern F32 lbl_803C6E88[][20];           // arc-length tables
void fn_801C9980(Curve*, Vec3f* pos, Vec3f* dir, float t);
}
// Build the arc-length table `row` of a curve with n samples: the curve is measured in nine steps of 1/9; entry j
// (1..n) is the curve parameter at which j/n of the length has been covered (linear within a step), entry 0 is 0.
extern "C" void fn_800A4158(void* unused, Curve* curve, int row, int n)
{
    F32 len[10];
    len[0] = 0.0f;
    Vec3f last = curve->p[0];
    int i;
    for (i = 1; i <= 9; i++) {
        PORT_TEMP0(Vec3f, pt);
        float t = (float)i / 9.0f;
        fn_801C9980(curve, &pt, 0, t);
        len[i] = len[i - 1] + (pt - last).Length();
        last = pt;
    }
    float s = len[9] / (float)n;
    lbl_803C6E88[row][0] = 0.0f;
    int seg = 1;
    float base = 0.0f;
    float step = s;
    float k = 1.0f / 9.0f;
    for (i = 0; i < n; i++) {
        while (seg <= 9 && s > len[seg]) {
            base += k;
            seg++;
        }
        lbl_803C6E88[row][i + 1] = (s - len[seg - 1]) / (len[seg] - len[seg - 1]) * k + base;
        s += step;
    }
}
