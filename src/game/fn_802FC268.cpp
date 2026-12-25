#include "port/types.h"
extern "C" void WaterPool__AddWakeActor(void* o, int x);
struct Ring {
    GP(GP(void)) a; S32 n;
    GP(void)& operator[](int k) {
        int m = n;
        while (k < 0) k += m;
        while (k >= m) k -= m;
        return a[k];
    }
};
extern "C" void fn_802FC268(GP(Ring)* o, int x) {
    unsigned n = (*o)->n;
    for (unsigned i = 0; i < n; i++) WaterPool__AddWakeActor((**o)[i], x);
}
