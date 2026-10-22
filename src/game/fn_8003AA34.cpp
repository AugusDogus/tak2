#include "port/types.h"
struct Quat { F32 x, y, z, w; };
extern "C" void fn_8029D25C(void*, Quat*, int);

// Apply a screen colour with a blend mode from command flags (0x40000/0x80000/0xc0000: modes
// 1-3, 0x100000: +0x10, not 0x200000: +0x20).
extern "C" void fn_8003AA34(void* cam, Quat* col, unsigned flags) {
    int mode = 0;
    switch (flags & 0xc0000) {
    case 0:
        break;
    case 0x40000:
        mode = 1;
        break;
    case 0x80000:
        mode = 2;
        break;
    case 0xc0000:
        mode = 3;
        break;
    }
    if (flags & 0x100000) mode |= 0x10;
    if (!(flags & 0x200000)) mode |= 0x20;
    Quat c = *col;
    fn_8029D25C(cam, &c, mode);
}
