// Memory of the matrix stacks.
#define OWNS_802B81D8
#include "game/functions.h"
#include "game/gfx.h"

extern "C" {
// Allocates one block for the matrices of all stacks. The projection stack also remembers the GX projection type of each level.
void MatrixStack__InitAll()
{
    int total = 0;
    int i;
    for (i = 0; i < kMatrixStack_Count; i++) total += lbl_803A95B0[i];
    Mtx44* matrices = (Mtx44*)MemAlloc(total * sizeof(Mtx44), 8);
    MatrixStack* stack = lbl_803DAF58;
    for (i = 0; i < kMatrixStack_Count; i++) {
        stack->base = matrices;
        matrices += lbl_803A95B0[i];
        stack->top = stack->base;
        stack->capacity = lbl_803A95B0[i];
        stack->depth = 0;
        stack->projectionTypes = 0;
        stack->projectionType = 0;
        stack++;
    }
    lbl_803DAF58[kMatrixStack_Projection].projectionType = lbl_803DAF58[kMatrixStack_Projection].projectionTypes =
        (S32*)MemAlloc(lbl_803A95B0[kMatrixStack_Projection] * sizeof(S32), 8);
}

// Does nothing.
void fn_802B96B0() {}
}
