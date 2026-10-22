// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RETF=fn_802FA9B4=1.0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
float fn_802FA9B4(void*, float, float);  // terrain height at (x, z)
void fn_8030329C(char* t, int node, float cx, float cz, float half);   // build the quadtree
void fn_8030349C(char*, int);
void fn_8030351C(char*, int);
}
static inline void Corner(char* t, int off, float x, float z)
{
    float h = fn_802FA9B4(t, x, z);
    F(F32, t, off) = x;
    F(F32, t, off + 4) = h;
    F(F32, t, off + 8) = z;
}
// Builds the terrain patch (t) over the unit square: its four corners (+0x160..) and centre (+0x190) sampled
// from the height field, the five corner normals (+0x19c..) cleared, then the quadtree from the root node and
// the two follow-up passes.
extern "C" void fn_80303674(char* t)
{
    Corner(t, 0x160, 0.0f, 0.0f);
    Corner(t, 0x16c, 1.0f, 0.0f);
    Corner(t, 0x178, 0.0f, 1.0f);
    Corner(t, 0x184, 1.0f, 1.0f);
    Corner(t, 0x190, 0.5f, 0.5f);
    for (int off = 0x19c; off <= 0x1cc; off += 0xc) {
        F(F32, t, off) = 0.0f;
        F(F32, t, off + 8) = 0.0f;
        F(F32, t, off + 4) = 0.0f;
    }
    fn_8030329C(t, 0, 0.5f, 0.5f, 0.5f);
    fn_8030349C(t, 0);
    fn_8030351C(t, 0);
}
