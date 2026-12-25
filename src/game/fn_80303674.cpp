// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RETF=fn_802FA9B4=1.0
#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct Patch {
    char pad[0x160];
    V3 corner[5];       // +0x160: four corners, then the centre
    V3 normal[5];       // +0x19c
};
extern "C" {
float fn_802FA9B4(Patch*, float, float);  // terrain height at (x, z)
void fn_8030329C(Patch*, int node, float cx, float cz, float half);   // build the quadtree
void fn_8030349C(Patch*, int);
void fn_8030351C(Patch*, int);
}
// Builds the terrain patch over the unit square: its four corners and centre sampled from the height field, the
// five normals cleared, then the quadtree from the root node and the two follow-up passes.
extern "C" void fn_80303674(Patch* t)
{
    t->corner[0].Set(0.0f, fn_802FA9B4(t, 0.0f, 0.0f), 0.0f);
    t->corner[1].Set(1.0f, fn_802FA9B4(t, 1.0f, 0.0f), 0.0f);
    t->corner[2].Set(0.0f, fn_802FA9B4(t, 0.0f, 1.0f), 1.0f);
    t->corner[3].Set(1.0f, fn_802FA9B4(t, 1.0f, 1.0f), 1.0f);
    t->corner[4].Set(0.5f, fn_802FA9B4(t, 0.5f, 0.5f), 0.5f);
    t->normal[0].Zero();
    t->normal[1].Zero();
    t->normal[2].Zero();
    t->normal[3].Zero();
    t->normal[4].Zero();
    fn_8030329C(t, 0, 0.5f, 0.5f, 0.5f);
    fn_8030349C(t, 0);
    fn_8030351C(t, 0);
}
