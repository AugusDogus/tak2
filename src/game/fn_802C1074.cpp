#include "port/types.h"
struct D {
    U32 mask; U32 attr[8]; S32 off; char pad[0xc]; S32 cnt; S32 o38, o3c, o40;
    S32 offs[8]; S32 kinds[8]; S32 total;
};
extern "C" void fn_802C1074(D* d, unsigned m, U32* src)
{
    d->mask = m;
    d->attr[0] = src[0];
    d->attr[1] = src[1];
    d->attr[2] = src[2];
    d->attr[3] = src[3];
    d->attr[4] = src[4];
    d->attr[5] = src[5];
    d->attr[6] = src[6];
    d->attr[7] = src[7];
    d->off = 0xc;
    if (m & 2) {
        d->o40 = 0xc;
        d->off = 0x18;
    }
    if (m & 1) {
        int o = d->off;
        d->o38 = o;
        d->off = o + 4;
    }
    if (m & 4) {
        int o = d->off;
        d->o3c = o;
        d->off = o + 4;
    }
    d->cnt = 0;
    for (int i = 0; i < 8; i++) {
        unsigned a = d->attr[i];
        if (a & 1) {
            d->offs[i] = d->off;
            d->kinds[i] = 1;
            d->off += 4;
            d->cnt++;
        }
        if (a & 2) {
            d->offs[i] = d->off;
            d->kinds[i] = 2;
            d->off += 8;
            d->cnt++;
        }
        if (a & 4) {
            d->offs[i] = d->off;
            d->kinds[i] = 3;
            d->off += 12;
            d->cnt++;
        }
        if (a & 8) {
            d->offs[i] = d->off;
            d->kinds[i] = 4;
            d->off += 16;
            d->cnt++;
        }
    }
    d->total = d->off;
}
