#include "port/types.h"
struct VArray { S32 x0; S32 count; S32 type; S32 frac; S32 stride; U8 stride8; char pad15[3]; GP(void) ptr; };   // 0x1c
extern "C" {
extern VArray lbl_803A9550[];            // texture coordinate arrays
extern S32 lbl_804058D4;                 // current texture coordinate
int fn_802B8D54(int);                    // component size
void GXSetArray(int, void*, unsigned char);   // GXSetArray
}
static inline unsigned char Low(const S32& v) { return ((const U8*)&v)[3]; }   // low byte of the big-endian guest word (an int& would bind a host temporary)
// Texture coordinate array of the current unit.
extern "C" void VertexStream__SetTexCoordArray(int count, int type, int frac, void* data)
{
    int t = lbl_804058D4;
    lbl_803A9550[t].count = count;
    lbl_803A9550[t].type = type;
    lbl_803A9550[t].frac = frac;
    lbl_803A9550[t].ptr = data;
    lbl_803A9550[t].stride = count * fn_802B8D54(type);
    lbl_803A9550[t].stride8 = Low(lbl_803A9550[t].stride) + frac;
    GXSetArray(t + 0xd, lbl_803A9550[t].ptr, lbl_803A9550[t].stride8);
}
