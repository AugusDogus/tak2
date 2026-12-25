#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Cell { V3 mid[4]; V3 ctr[4]; V3 midN[4]; V3 ctrN[4]; };   // edge mid-points, child centres, their normals
struct Node { U8 a[3]; U8 kid[4]; char r[24]; };
struct Patch {
    char pad[0x144];
    GP(Node) nodes;     // +0x144
    char pad148[0x15c - 0x148];
    GP(Cell) cells;     // +0x15c
};
extern "C" {
extern const F32 lbl_8038AE30[4];        // child x offsets (in half extents)
extern const F32 lbl_8038AE40[4];        // child z offsets
float fn_802FA9B4(Patch*, float, float);  // terrain height at (x, z)
void fn_80300AD8(Patch*, int, Node*, U8);
}
// Fill the sample points of quadtree node `node` of a terrain patch for the square centred at (cx, cz) with half
// extent `half`: the four edge mid-points and the four child centres with their heights, the matching normals
// zeroed; existing children are filled recursively and each quadrant is then linked (fn_80300AD8).
extern "C" void fn_8030329C(Patch* t, int node, float cx, float cz, float half)
{
    Cell* c = &t->cells[node];
    c->mid[2].Set(cx, fn_802FA9B4(t, cx, cz - half), cz - half);
    c->mid[3].Set(cx, fn_802FA9B4(t, cx, cz + half), cz + half);
    c->mid[0].Set(cx - half, fn_802FA9B4(t, cx - half, cz), cz);
    c->mid[1].Set(cx + half, fn_802FA9B4(t, cx + half, cz), cz);
    c->midN[2].Set(0.0f, 0.0f, 0.0f);
    c->midN[3].Set(0.0f, 0.0f, 0.0f);
    c->midN[0].Set(0.0f, 0.0f, 0.0f);
    c->midN[1].Set(0.0f, 0.0f, 0.0f);
    half *= 0.5f;
    Node* n = &t->nodes[node];
    for (int q = 0; q <= 3; q++) {
        float x = half * lbl_8038AE30[q] + cx;
        float z = half * lbl_8038AE40[q] + cz;
        c->ctr[q].Set(x, fn_802FA9B4(t, x, z), z);
        c->ctrN[q].x = 0.0f;
        c->ctrN[q].y = 0.0f;
        c->ctrN[q].z = 0.0f;
        if (n->kid[q] != 0xff) fn_8030329C(t, n->kid[q], x, z, half);
        fn_80300AD8(t, node, n, q);
    }
}
