#include "port/types.h"
struct VArray { S32 enabled; char pad[0x18]; };   // 0x1c
extern "C" {
extern VArray lbl_803A94FC;              // positions
extern VArray lbl_803A9518;              // colours
extern VArray lbl_803A9534;
extern VArray lbl_803A9550[];            // texture coordinates
extern S32 lbl_804058D4;                 // current texture coordinate
}
// Enable vertex array kind (0 position, 1 colour, 2, 3 current texture coordinate).
extern "C" void VertexStream__Enable(int kind)
{
    switch (kind) {
    case 0: lbl_803A94FC.enabled = 1; break;
    case 1: lbl_803A9518.enabled = kind; break;
    case 2: lbl_803A9534.enabled = 1; break;
    case 3: lbl_803A9550[lbl_804058D4].enabled = 1; break;
    }
}
