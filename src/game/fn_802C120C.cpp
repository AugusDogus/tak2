#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
extern "C" {
extern const F32 lbl_80384A18[];       // 0.0
extern const F32 lbl_80384A1C[];       // 1.0
extern const F32 lbl_80384A20[];       // 0.866 (cos 30)
extern const F32 lbl_80384A24[];       // 0.5
extern const F32 lbl_80384A28[];       // -0.5
extern const F32 lbl_80384A2C[];       // -0.866
extern const F32 lbl_80384A30[];       // -1.0
extern const F32 lbl_80384A34[];       // -0.0
}
struct V2 { F32 x, y; };
struct V3 { F32 x, y, z; };
extern "C" V3 lbl_803DA594[4];           // unit quad corners
extern "C" V2 lbl_803DA5C4[4];           // unit quad texture coordinates
extern "C" V3 lbl_803DA624[12];          // unit circle in xy, 30 degree steps
// Static initialisation of the TU's constant tables (priority 0xffff; nothing to destroy).
extern "C" void fn_802C120C(int init, int prio)
{
    if (prio != 0xffff || !init) return;
    const float z = lbl_80384A18[0], o = lbl_80384A1C[0];
    const float c = lbl_80384A20[0], h = lbl_80384A24[0], nh = lbl_80384A28[0];
    const float nc = lbl_80384A2C[0], no = lbl_80384A30[0], nz = lbl_80384A34[0];
    const float quad[4][2] = { { z, z }, { o, z }, { o, o }, { z, o } };
    for (int i = 0; i < 4; i++) {
        lbl_803DA594[i].x = quad[i][0]; lbl_803DA594[i].y = quad[i][1]; lbl_803DA594[i].z = z;
        lbl_803DA5C4[i].x = quad[i][0]; lbl_803DA5C4[i].y = quad[i][1];
    }
    const float circle[12][2] = {
        { o, z }, { c, h }, { h, c }, { z, o }, { nh, c }, { nc, h },
        { no, z }, { nc, nh }, { nh, nc }, { nz, no }, { h, nc }, { c, nh },
    };
    for (int i = 0; i < 12; i++) {
        lbl_803DA624[i].x = circle[i][0]; lbl_803DA624[i].y = circle[i][1]; lbl_803DA624[i].z = z;
    }
}
