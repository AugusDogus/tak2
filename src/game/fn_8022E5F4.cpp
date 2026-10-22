#include "port/types.h"
extern "C" const float lbl_8037F830[];
struct V { F32 x, y, z; };
extern "C" void fn_8022E5F4(char* o) {
    *(U32*)(o + 0x20) = *(U32*)(o + 0x20) | 2;
    float z = lbl_8037F830[0];
    V* acc = (V*)(o + 0x80);
    acc->x = z; acc->z = z; acc->y = z;
    char* p = *(GP(char)*)(o + 0x34);
    int n = 0;
    if (p) n = *(S32*)(p + 0x18);
    if (n > 0) {
        char* e = o + 0x28;
        int off = 0;
        do {
            char* t = *(GP(char)*)(e + 0xc);
            char* q = *(GP(char)*)(*(GP(char)*)(t + 0x20) + off);
            V v = *(V*)(q + 8);
            off += 0x4c;
            V r;
            r.x = acc->x + v.x;
            r.y = acc->y + v.y;
            r.z = acc->z + v.z;
            *acc = r;
        } while (--n);
    }
}
