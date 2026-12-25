#include "port/types.h"
extern "C" { extern S32 lbl_803A81F4[256]; extern S32 lbl_803A85F4[256]; }
// Registers a callback pair in the first free slot; returns the slot index (0 when full).
extern "C" unsigned char TerrainMesh__RegisterPart(int a, int b)
{
    for (int i = 0; i < 256; i++) {
        if (lbl_803A81F4[i] == 0) {
            lbl_803A81F4[i] = a;
            lbl_803A85F4[i] = b;
            unsigned char r = i;
            return r;
        }
    }
    return 0;
}
