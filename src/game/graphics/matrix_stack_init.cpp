// Memory of the matrix stacks.
#include "game/functions.h"
#include "game/gfx.h"

S32 kMatrixStackSizes[kMatrixStack_Count] = { 8, 16, 16 }; // capacity of each matrix stack
MatrixStack gMatrixStacks[kMatrixStack_Count];
S32 gCurrentMatrixStack = kMatrixStack_Projection; // MatrixStackId
S32 gProjectionType;                           // current GX projection type

extern "C" {
// Allocates one block for the matrices of all stacks. The projection stack also remembers the GX projection type of each level.
void MatrixStack__InitAll()
{
    int total = 0;
    int i;
    for (i = 0; i < kMatrixStack_Count; i++) total += kMatrixStackSizes[i];
    Mtx44* matrices = (Mtx44*)MemAlloc(total * sizeof(Mtx44), 8);
    MatrixStack* stack = gMatrixStacks;
    for (i = 0; i < kMatrixStack_Count; i++) {
        stack->base = matrices;
        matrices += kMatrixStackSizes[i];
        stack->top = stack->base;
        stack->capacity = kMatrixStackSizes[i];
        stack->depth = 0;
        stack->projectionTypes = 0;
        stack->projectionType = 0;
        stack++;
    }
    gMatrixStacks[kMatrixStack_Projection].projectionType = gMatrixStacks[kMatrixStack_Projection].projectionTypes =
        (S32*)MemAlloc(kMatrixStackSizes[kMatrixStack_Projection] * sizeof(S32), 8);
}

// Called by Gfx__Initialize; does nothing.
void MatrixStack__OnGfxInitialize() {}
}
