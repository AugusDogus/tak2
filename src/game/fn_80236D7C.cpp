#include "port/types.h"
extern "C" { extern S32 lbl_803A81F4[256]; extern S32 lbl_803A85F4[256]; }
// Frees a callback slot; returns whether it was in use.
extern "C" int TerrainMesh__UnregisterPart(unsigned char i)
{
    if (!lbl_803A81F4[i]) return 0;
    lbl_803A81F4[i] = 0;
    lbl_803A85F4[i] = 0;
    return 1;
}
