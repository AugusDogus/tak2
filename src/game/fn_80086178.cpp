#include "port/types.h"
#include "math/vec.h"
extern "C" {
unsigned char fn_80084CC0(char*, char*, int);
Vec3f fn_8023BF5C(char*, int);
Vec3f CActor_GetBonePos(char*, int);
}
// Position of a model point (bone or node, by the model's flag 4); the picked index goes to *out.
extern "C" Vec3f fn_80086178(char* o, char* m, int part, char* out)
{
    unsigned char k = fn_80084CC0(o, m, part);
    if (out) *out = k;
    Vec3f r;
    if (*(U32*)(*(GP(char)*)o + 0x40) & 4) r = fn_8023BF5C(m, k);
    else r = CActor_GetBonePos(m, k);
    return r;
}
