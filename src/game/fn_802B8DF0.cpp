#include "port/types.h"
extern "C" {
extern int lbl_803A94FC[], lbl_803A9518[], lbl_803A9534[];
extern S32 lbl_803A9550[];               // 0x1c-byte records
extern S32 lbl_804058D4;                 // current record
}
// Reset counter k (0..3).
extern "C" void VertexStream__Disable(int k)
{
    switch (k) {
    case 0: lbl_803A94FC[0] = k; break;
    case 1: lbl_803A9518[0] = 0; break;
    case 2: lbl_803A9534[0] = 0; break;
    case 3: *(S32*)((char*)lbl_803A9550 + lbl_804058D4 * 0x1c) = 0; break;
    }
}
