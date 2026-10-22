#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=0,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xfffe
extern "C" {
extern const F32 lbl_80380150[];       // 0.0
extern const F32 lbl_80380154[];       // 1.0
}
struct V2 { F32 x, y; };
struct V3 { F32 x, y, z; };
extern "C" V3 lbl_803D570C[4];           // unit quad corners
extern "C" V2 lbl_803D573C[4];           // unit quad texture coordinates
// Static initialisation of the unit quad tables (priority 0xffff).
extern "C" void fn_80239768(int init, int prio)
{
    if (prio != 0xffff || !init) return;
    const float z = lbl_80380150[0], o = lbl_80380154[0];
    const float quad[4][2] = { { z, z }, { o, z }, { o, o }, { z, o } };
    for (int i = 0; i < 4; i++) {
        lbl_803D570C[i].x = quad[i][0]; lbl_803D570C[i].y = quad[i][1]; lbl_803D570C[i].z = z;
        lbl_803D573C[i].x = quad[i][0]; lbl_803D573C[i].y = quad[i][1];
    }
}
