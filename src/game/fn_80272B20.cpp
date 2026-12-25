// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int MemFree(void*);
}
// Releases the three blocks of the record at +0xc and clears the slot; returns whether all succeeded (1 when there was no record).
extern "C" int RenderInstance__FreeInstanceData(void *arg0) {
    void *ptr = PORT_F(GP(void), arg0, 12);
    int v1;
    int v2;
    if (ptr != 0) {
        v1 = MemFree(PORT_F(GP(void), ptr, 20));
        v2 = MemFree(PORT_F(GP(void), ptr, 16));
        v1 = (v1 != 0) & (v2 != 0);
        v2 = MemFree(ptr);
        v1 = (v1 != 0) & (v2 != 0);
        PORT_F(GP(void), arg0, 12) = 0;
        return v1;
    }
    return 1;
}
