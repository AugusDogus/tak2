#include "port/types.h"
struct TypeId { S32 val; S32 mask; };
extern "C" TypeId lbl_803C5D5C[];
struct Obj { S32 id; };
// Checked cast: the object's interface at +0x194 when its type id matches lbl_803C5D5C, else 0.
extern "C" char* fn_80070900(Obj* o)
{
    if ((o->id & lbl_803C5D5C[0].mask) == lbl_803C5D5C[0].val) return o ? (char*)o + 0x194 : 0;
    return 0;
}
