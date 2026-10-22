#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
extern "C" {
extern const F32 lbl_8037FF38[];       // 1.0
extern const F32 lbl_8037FF3C[];       // -1.0
extern signed char lbl_80405FB4;
extern signed char lbl_80405FB5;
extern signed char lbl_80405FB6;
}
struct V3 { F32 x, y, z; };
extern "C" V3 lbl_803D56AC[8];           // cube corners (+-1), x varying fastest
// Static initialisation of the cube corner table and three -1 bytes, priority 0xffff.
extern "C" void fn_80237978(int init, int prio)
{
    if (prio != 0xffff || !init) return;
    const float p = lbl_8037FF38[0], n = lbl_8037FF3C[0];
    const float c[8][3] = {
        { p, p, p }, { n, p, p }, { p, n, p }, { n, n, p },
        { p, p, n }, { n, p, n }, { p, n, n }, { n, n, n },
    };
    for (int i = 0; i < 8; i++) {
        lbl_803D56AC[i].x = c[i][0]; lbl_803D56AC[i].y = c[i][1]; lbl_803D56AC[i].z = c[i][2];
    }
    lbl_80405FB6 = -1;
    lbl_80405FB4 = -1;
    lbl_80405FB5 = -1;
}
