#include "port/types.h"
struct M4 { F32 m[4][4]; };
struct Prim;
struct Tex;
struct Grid {
    char pad0[0x80];
    S32 cols;           // +0x80
    S32 rows;           // +0x84
    char pad88[0xa8 - 0x88];
    GP(Prim) prim;      // +0xa8
};
extern "C" {
extern M4 lbl_803D5FB8;
extern M4 lbl_803E75B0;
void fn_802BDD70(Prim*, int, Tex*, int, int, int, int, int);
void fn_802BE39C(Prim*, void*, M4*, M4*, int);
}
// Draw the grid mesh with a texture.
extern "C" void Distort__DrawMesh(Grid* g, Tex* tex, void* view)
{
    fn_802BDD70(g->prim, 0, tex, 3, 0, 0, 1, 1);
    fn_802BE39C(g->prim, view, &lbl_803D5FB8, &lbl_803E75B0, 0);
}
