#include "port/types.h"
extern "C" { extern char lbl_80382F30[]; extern const F32 lbl_80382B88[]; int strlen(const char* s); void* Heap_NewArray(int n); int strcpy(char* d, const char* s); }
struct O { S32 a; GP(char) name; F32 f; S32 c; S32 d; GP(char) vt; };
extern "C" O* Path__Construct(O* o, const char* s) {
    o->vt = lbl_80382F30;
    o->name = (char*)Heap_NewArray(strlen(s) + 1);
    strcpy(o->name, s);
    o->c = 1;
    o->f = lbl_80382B88[0];
    o->a = 0;
    o->d = 0;
    return o;
}
