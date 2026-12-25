// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { S32 f0; U16 f4; char pad[18]; } RTEnt;
typedef struct { char pad[160]; GP(RTEnt) ptrs[1]; } TexTables;
extern TexTables lbl_803DAE68[];
void fn_802C0368(unsigned short, int);
void TextureMgr__BindRenderTarget(int a, int b, int c) {
    fn_802C0368(lbl_803DAE68[0].ptrs[a][b & 0x7FFF].f4, c);
}
}
