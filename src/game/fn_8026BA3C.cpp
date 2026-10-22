#include "port/types.h"
extern "C" { extern char lbl_80382F30[]; extern const F32 lbl_80382B88[]; int fn_80190E70(const char* s); void* fn_801BB95C(int n); void fn_80190DEC(char* d, const char* s); }
struct O { S32 a; GP(char) name; F32 f; S32 c; S32 d; GP(char) vt; };
extern "C" O* fn_8026BA3C(O* o, const char* s) {
    o->vt = lbl_80382F30;
    o->name = (char*)fn_801BB95C(fn_80190E70(s) + 1);
    fn_80190DEC(o->name, s);
    o->c = 1;
    o->f = lbl_80382B88[0];
    o->a = 0;
    o->d = 0;
    return o;
}
