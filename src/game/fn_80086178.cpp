#include "port/types.h"
#include "math/vec.h"
extern "C" {
char fn_80084CC0(char*, int, int);
void fn_8023BF5C(Vec3f*, int, char);
void fn_8023BE98(Vec3f*, int, char);
}
// Position of a model point (bone or node, by the model's flag 4); the picked index goes to *out.
extern "C" Vec3f fn_80086178(char* m, int idx, int b, char* out)
{
    char k = fn_80084CC0(m, idx, b);
    if (out) *out = k;
    Vec3f r;
    Vec3f t;
    if (*(U32*)(*(GP(char)*)m + 0x40) & 4) fn_8023BF5C(&t, idx, k);
    else fn_8023BE98(&t, idx, k);
    r = t;
    return r;
}
