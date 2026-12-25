#include "port/types.h"
extern "C" void fn_802FD048(void* o, float f, int x);
extern "C" const float lbl_803D5278[];
struct Ring {
    GP(GP(void)) a; S32 n;
    GP(void)& operator[](int k) {
        int m = n;
        while (k < 0) k += m;
        while (k >= m) k -= m;
        return a[k];
    }
};
extern "C" void fn_802FC0DC(GP(Ring)* o, int x) {
    float f = lbl_803D5278[0];
    unsigned n = (*o)->n;
    for (unsigned i = 0; i < n; i++) fn_802FD048((**o)[i], f, x);
}
