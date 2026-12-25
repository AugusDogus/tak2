#include "port/types.h"
struct VArray { S32 x0; S32 count; S32 type; S32 frac; S32 stride; unsigned char stride8; char pad15[3]; GP(void) ptr; };   // 0x1c
extern "C" {
extern VArray lbl_803A94FC;              // position array
int fn_802B8D54(int);                    // component size
void GXSetArray(int, void*, unsigned char);   // GXSetArray
}
// Position array: count components of type, frac bits, data.
extern "C" void VertexStream__SetPositionArray(int count, int type, int frac, void* data)
{
    VArray* a = &lbl_803A94FC;
    a->count = count;
    a->type = type;
    a->ptr = data;
    a->frac = frac;
    a->stride = count * fn_802B8D54(type);
    a->stride8 = ((unsigned char*)&a->stride)[3] + frac;
    GXSetArray(9, a->ptr, a->stride8);
}
