#include "port/types.h"
struct Mesh;
struct Grid {
    char pad0[0x80];
    S32 cols;           // +0x80
    S32 rows;           // +0x84
    char pad88[0xa8 - 0x88];
    GP(Mesh) mesh;      // +0xa8
};
extern "C" int fn_802BDA0C(Mesh*, U16*, unsigned);
// Build the index buffer of a grid: one triangle strip per row of cells.
extern "C" void fn_8030B5BC(Grid* g)
{
    U16* idx = new U16[g->cols * 2 + 2];
    for (int i = 0; i < g->rows; i++) {
        int n = 0;
        for (int j = 0; j < g->cols; j++) {
            idx[n++] = j + g->cols * i;
            idx[n++] = j + g->cols * (i + 1);
        }
        idx[n++] = g->cols * i;
        idx[n++] = g->cols * (i + 1);
        fn_802BDA0C(g->mesh, idx, (U16)n);
    }
    if (idx) delete[] idx;
}
