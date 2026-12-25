#include "port/types.h"
struct TypeId { S32 val; S32 mask; };
extern "C" TypeId kClass_Avatar[];
struct Obj { S32 id; };
// Checked cast: the object's interface at +0x194 when its type id matches kClass_Avatar, else 0.
extern "C" char* fn_80070900(Obj* o)
{
    if ((o->id & kClass_Avatar[0].mask) == kClass_Avatar[0].val) return o ? (char*)o + 0x194 : 0;
    return 0;
}
