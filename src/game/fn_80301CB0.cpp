// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x2030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x2030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xff030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xff030000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x2ff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x2ff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xffff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xffff0000
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x203ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x203ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xff03ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xff03ff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0x2ffff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0x2ffff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0x1,0x9200000c=0xffffff00
// ppcdiff-sweep: prange=0x92000018:0:5 PPC_ARGS=a3=0x92000000,a4=0 PPC_POKE=0x92000008=0xff,0x9200000c=0xffffff00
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
void fn_80301A34(Water* w, int side, int base, int cell, Node* n, int q, int q2);
void fn_80300F5C(Water* w, int vi, Vec3f* pos, Vec3f* nrm);
}
// Emits the vertices of quadrant q of node n behind vertex `base`: the fan of fn_80301A34, turned so that it starts at the
// first existing neighbour, then one edge point per neighbour cell. Writes the shape (index strip kind) to *kind and
// returns the number of vertices.
extern "C" int fn_80301CB0(Water* w, int cell, Node* n, int q, int base, U8* kind)
{
    int count = 5;
    switch (n->count[q]) {
    case 0:
        fn_80301A34(w, 0, base, cell, n, q, n->quad);
        *kind = 0;
        break;
    case 1:
        *kind = 1;
        if (n->around[q][2] != 0xff) {
            fn_80301A34(w, 1, base, cell, n, q, n->quad);
            count = 6;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
        } else if (n->around[q][3] != 0xff) {
            fn_80301A34(w, 3, base, cell, n, q, n->quad);
            count = 6;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
        } else if (n->around[q][1] != 0xff) {
            fn_80301A34(w, 2, base, cell, n, q, n->quad);
            count = 6;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
        } else {
            fn_80301A34(w, 0, base, cell, n, q, n->quad);
            count = 6;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
        }
        break;
    case 2:
        *kind = 3;
        if (n->around[q][2] != 0xff) {
            if (n->around[q][3] != 0xff) {
                *kind = 2;
                fn_80301A34(w, 1, base, cell, n, q, n->quad);
                count = 7;
                fn_80300F5C(w, base + 5, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
                fn_80300F5C(w, base + 6, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
            } else if (n->around[q][0] != 0xff) {
                fn_80301A34(w, 0, base, cell, n, q, n->quad);
                count = 7;
                fn_80300F5C(w, base + 5, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
                fn_80300F5C(w, base + 6, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
            } else {
                fn_80301A34(w, 1, base, cell, n, q, n->quad);
                count = 7;
                fn_80300F5C(w, base + 5, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
                fn_80300F5C(w, base + 6, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
            }
        } else if (n->around[q][0] != 0xff) {
            if (n->around[q][1] != 0xff) {
                *kind = 2;
                fn_80301A34(w, 0, base, cell, n, q, n->quad);
                count = 7;
                fn_80300F5C(w, base + 5, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
                fn_80300F5C(w, base + 6, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
            } else {
                fn_80301A34(w, 3, base, cell, n, q, n->quad);
                count = 7;
                fn_80300F5C(w, base + 5, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
                fn_80300F5C(w, base + 6, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
            }
        } else {
            fn_80301A34(w, 2, base, cell, n, q, n->quad);
            count = 7;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
            fn_80300F5C(w, base + 6, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
        }
        break;
    case 3:
        if (n->around[q][2] == 0xff) {
            fn_80301A34(w, 3, base, cell, n, q, n->quad);
            count = 8;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
            fn_80300F5C(w, base + 6, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
            fn_80300F5C(w, base + 7, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
        } else if (n->around[q][3] == 0xff) {
            fn_80301A34(w, 1, base, cell, n, q, n->quad);
            count = 8;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
            fn_80300F5C(w, base + 6, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
            fn_80300F5C(w, base + 7, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
        } else if (n->around[q][1] == 0xff) {
            fn_80301A34(w, 0, base, cell, n, q, n->quad);
            count = 8;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
            fn_80300F5C(w, base + 6, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
            fn_80300F5C(w, base + 7, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
        } else {
            fn_80301A34(w, 2, base, cell, n, q, n->quad);
            count = 8;
            fn_80300F5C(w, base + 5, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
            fn_80300F5C(w, base + 6, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
            fn_80300F5C(w, base + 7, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
        }
        *kind = 4;
        break;
    case 4:
        fn_80301A34(w, 0, base, cell, n, q, n->quad);
        count = 9;
        fn_80300F5C(w, base + 5, &w->cells[n->around[q][0]].edge[1], &w->cells[n->around[q][0]].edgeN[1]);
        fn_80300F5C(w, base + 6, &w->cells[n->around[q][2]].edge[3], &w->cells[n->around[q][2]].edgeN[3]);
        fn_80300F5C(w, base + 7, &w->cells[n->around[q][1]].edge[0], &w->cells[n->around[q][1]].edgeN[0]);
        fn_80300F5C(w, base + 8, &w->cells[n->around[q][3]].edge[2], &w->cells[n->around[q][3]].edgeN[2]);
        *kind = 5;
        break;
    }
    return count;
}
