// ppcdiff-run: PPC_ARGS=a2=2,a3=100,a4=0,a6=3,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02030000,0x9210001f=0x01030000,0x9210003e=0x02000000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=3,a3=100,a4=0,a6=1,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0x01000000,0x9210003e=0xff010000,0x9210005d=0x01010000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0x02000000,0x9210003e=0x03030000,0x9210005d=0x02010000
// ppcdiff-run: PPC_ARGS=a2=3,a3=0,a4=0,a6=0,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03000000,0x9210001f=0xff010000,0x9210003e=0x03000000,0x9210005d=0xff000000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=3,a6=2,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff020000,0x9210001f=0xff020000,0x9210003e=0xff020000,0x9210005d=0xff010000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=3,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff000000,0x9210001f=0x01020000,0x9210003e=0xff030000,0x9210005d=0xff010000
// ppcdiff-run: PPC_ARGS=a2=3,a3=100,a4=3,a6=0,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01000000,0x9210001f=0xff000000,0x9210003e=0x02000000,0x9210005d=0x02000000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=3,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff010000,0x9210001f=0xff010000,0x9210003e=0xff000000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=3,a6=2,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02030000,0x9210001f=0xff020000,0x9210003e=0xff010000,0x9210005d=0xff010000
// ppcdiff-run: PPC_ARGS=a2=3,a3=0,a4=3,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01000000,0x9210001f=0x03020000,0x9210003e=0xff020000,0x9210005d=0x01020000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=0,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0xff010000,0x9210003e=0xff000000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=0,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0x03020000,0x9210003e=0x01000000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=3,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03000000,0x9210001f=0x01010000,0x9210003e=0xff000000,0x9210005d=0x02030000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01010000,0x9210001f=0xff000000,0x9210003e=0x01020000,0x9210005d=0x03020000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=0,a6=2,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff010000,0x9210001f=0xff010000,0x9210003e=0xff000000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff030000,0x9210001f=0x03010000,0x9210003e=0x03010000,0x9210005d=0xff010000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=1,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0xff010000,0x9210003e=0xff010000,0x9210005d=0x03020000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=0,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff000000,0x9210001f=0xff020000,0x9210003e=0xff030000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=2,a3=100,a4=0,a6=0,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff020000,0x9210001f=0x03010000,0x9210003e=0x03030000,0x9210005d=0x01000000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01010000,0x9210001f=0xff010000,0x9210003e=0xff010000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=2,a3=100,a4=0,a6=1,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff010000,0x9210001f=0xff030000,0x9210003e=0xff000000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=0,a6=3,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02010000,0x9210001f=0x02020000,0x9210003e=0xff010000,0x9210005d=0x01010000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=3,a6=3,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02030000,0x9210001f=0xff010000,0x9210003e=0x03020000,0x9210005d=0x03010000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=3,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff020000,0x9210001f=0x02000000,0x9210003e=0x03000000,0x9210005d=0x03000000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=3,a6=0,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff000000,0x9210001f=0x02000000,0x9210003e=0x01010000,0x9210005d=0x02010000
// ppcdiff-run: PPC_ARGS=a2=1,a3=100,a4=0,a6=3,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02030000,0x9210001f=0xff000000,0x9210003e=0x03020000,0x9210005d=0x02030000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=3,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01010000,0x9210001f=0x02010000,0x9210003e=0xff000000,0x9210005d=0x02000000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=3,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02020000,0x9210001f=0x02020000,0x9210003e=0x02000000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=3,a6=2,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0xff010000,0x9210003e=0xff000000,0x9210005d=0x02030000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01000000,0x9210001f=0xff010000,0x9210003e=0xff030000,0x9210005d=0x02010000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=1,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01020000,0x9210001f=0x01020000,0x9210003e=0x01000000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=3,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff020000,0x9210001f=0x03000000,0x9210003e=0x03020000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=2,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0x01020000,0x9210003e=0xff000000,0x9210005d=0x01030000
// ppcdiff-run: PPC_ARGS=a2=2,a3=100,a4=3,a6=2,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01030000,0x9210001f=0x02010000,0x9210003e=0xff020000,0x9210005d=0x03030000
// ppcdiff-run: PPC_ARGS=a2=1,a3=100,a4=0,a6=2,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01010000,0x9210001f=0x01010000,0x9210003e=0xff030000,0x9210005d=0x03020000
// ppcdiff-run: PPC_ARGS=a2=3,a3=100,a4=0,a6=3,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01000000,0x9210001f=0xff000000,0x9210003e=0xff010000,0x9210005d=0x02010000
// ppcdiff-run: PPC_ARGS=a2=3,a3=100,a4=3,a6=0,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0x01000000,0x9210003e=0x01030000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0x02020000,0x9210003e=0x02010000,0x9210005d=0xff000000
// ppcdiff-run: PPC_ARGS=a2=1,a3=100,a4=0,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff010000,0x9210001f=0x03020000,0x9210003e=0x02000000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=1,a3=100,a4=3,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03000000,0x9210001f=0x01030000,0x9210003e=0xff020000,0x9210005d=0xff000000
// ppcdiff-run: PPC_ARGS=a2=2,a3=100,a4=3,a6=2,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0x03020000,0x9210003e=0xff000000,0x9210005d=0x01010000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=3,a6=2,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03010000,0x9210001f=0x01020000,0x9210003e=0xff000000,0x9210005d=0x03010000
// ppcdiff-run: PPC_ARGS=a2=3,a3=0,a4=0,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0xff030000,0x9210003e=0x01000000,0x9210005d=0x01020000
// ppcdiff-run: PPC_ARGS=a2=3,a3=0,a4=3,a6=1,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff030000,0x9210001f=0xff030000,0x9210003e=0x01010000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03000000,0x9210001f=0x03030000,0x9210003e=0xff020000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=0,a6=2,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03020000,0x9210001f=0xff030000,0x9210003e=0x03010000,0x9210005d=0xff010000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=3,a6=3,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0x01010000,0x9210003e=0xff010000,0x9210005d=0xff000000
// ppcdiff-run: PPC_ARGS=a2=2,a3=100,a4=0,a6=1,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0x03010000,0x9210003e=0x02030000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=0,a6=3,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02010000,0x9210001f=0x01000000,0x9210003e=0x02000000,0x9210005d=0x03030000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=0,a6=0,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff010000,0x9210001f=0xff030000,0x9210003e=0x02000000,0x9210005d=0x03010000
// ppcdiff-run: PPC_ARGS=a2=0,a3=0,a4=3,a6=0,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x01010000,0x9210001f=0x02020000,0x9210003e=0x01010000,0x9210005d=0x01030000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=3,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03030000,0x9210001f=0x02010000,0x9210003e=0x01020000,0x9210005d=0xff000000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=0,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03020000,0x9210001f=0xff020000,0x9210003e=0x01010000,0x9210005d=0x02010000
// ppcdiff-run: PPC_ARGS=a2=0,a3=100,a4=3,a6=0,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02030000,0x9210001f=0x03020000,0x9210003e=0x01030000,0x9210005d=0xff000000
// ppcdiff-run: PPC_ARGS=a2=2,a3=0,a4=0,a6=1,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff000000,0x9210001f=0x01030000,0x9210003e=0xff000000,0x9210005d=0x03010000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff020000,0x9210001f=0x01030000,0x9210003e=0x02030000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=1,a7=1 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x03020000,0x9210001f=0x02010000,0x9210003e=0x02010000,0x9210005d=0xff030000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=0,a6=3,a7=3 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02020000,0x9210001f=0x01020000,0x9210003e=0x02030000,0x9210005d=0x01030000
// ppcdiff-run: PPC_ARGS=a2=3,a3=0,a4=0,a6=0,a7=0 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0xff000000,0x9210001f=0x01020000,0x9210003e=0x02000000,0x9210005d=0x03010000
// ppcdiff-run: PPC_ARGS=a2=1,a3=0,a4=3,a6=0,a7=2 PPC_POKE=a1+0x144=0x92100000,a1+0x15c=0x92200000,a5+0=0x02000000,0x9210001f=0x03010000,0x9210003e=0xff020000,0x9210005d=0xff020000
// ppcdiff-run: PPC_ARGS=a2=1,a6=2,a7=1 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
// Quadtree node of the water patch, 0x1f bytes.
struct Node {
    U8 parent;          // +0x00 parent node, 0xff = none
    U8 quad;            // +0x01 quadrant of the parent this node fills
    U8 b2;
    U8 child[4];        // +0x03
    U8 side[4];         // +0x07 neighbours
    U8 around[4][4];    // +0x0b per quadrant: the cells sharing its centre corner, 0xff = none
    U8 count[4];        // +0x1b per quadrant: how many of them exist
};
struct Cell {
    Vec3f edge[4];      // +0x00
    Vec3f mid[4];       // +0x30
    Vec3f edgeN[4];     // +0x60
    Vec3f midN[4];      // +0x90
};
struct Water {
    char pad0[0x144];
    GP(Node) nodes;     // +0x144
    char pad148[0x15c - 0x148];
    GP(Cell) cells;     // +0x15c
    Vec3f border[5];    // +0x160
    Vec3f borderN[5];   // +0x19c
};
extern "C" {
extern S32 lbl_8038AD60[4][4], lbl_8038ADA0[4][4], lbl_8038AD20[4][4], lbl_8038ACE0[4][4];   // vertex slot, by side and quadrant
void fn_80300F5C(Water* w, int vi, Vec3f* pos, Vec3f* nrm);
}
static inline int Pick(int c, int a, int b) { if (!c) return b; return a; }
// Writes the five vertices of one corner fan of the water patch: the middle point of the cell's quadrant q, its two edge points,
// the point shared with the neighbour found by following the parents that stay in quadrant q, and the middle point of the
// parent cell. Missing cells use the patch's own border points.
extern "C" void fn_80301A34(Water* w, int side, int base, int cell, Node* n, int q, int q2)
{
    int xe = Pick(q & 1, 1, 0);
    int ye = Pick(q & 2, 3, 2);
    fn_80300F5C(w, base + 2, &w->cells[cell].mid[q], &w->cells[cell].midN[q]);
    fn_80300F5C(w, base + lbl_8038AD60[side][q], &w->cells[cell].edge[ye], &w->cells[cell].edgeN[ye]);
    fn_80300F5C(w, base + lbl_8038ADA0[side][q], &w->cells[cell].edge[xe], &w->cells[cell].edgeN[xe]);
    Node* p = n;
    while (p->quad == q && p->parent != 0xff)
        p = &w->nodes[p->parent];
    Vec3f* pos;
    Vec3f* nrm;
    if (p->parent == 0xff) {
        pos = &w->border[q];
        nrm = &w->borderN[q];
    } else if ((p->quad & 2) == (q & 2)) {
        pos = &w->cells[p->parent].edge[ye];
        nrm = &w->cells[p->parent].edgeN[ye];
    } else if ((p->quad & 1) == (q & 1)) {
        pos = &w->cells[p->parent].edge[xe];
        nrm = &w->cells[p->parent].edgeN[xe];
    } else {
        p = &w->nodes[p->parent];
        if (p->parent == 0xff) {
            pos = &w->border[4];
            nrm = &w->borderN[4];
        } else {
            pos = &w->cells[p->parent].mid[p->quad];
            nrm = &w->cells[p->parent].midN[p->quad];
        }
    }
    fn_80300F5C(w, base + lbl_8038AD20[side][q], pos, nrm);
    if (n->parent == 0xff) {
        pos = &w->border[4];
        nrm = &w->borderN[4];
    } else {
        pos = &w->cells[n->parent].mid[q2];
        nrm = &w->cells[n->parent].midN[q2];
    }
    fn_80300F5C(w, base + lbl_8038ACE0[side][q], pos, nrm);
}
