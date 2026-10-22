#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=0x92400000 PPC_POKE=0x92000160=0x92100000,0x9210000c=4,0x92000164=0x92200000,0x92000168=0x92300000,0x92200000=1,0x92200004=2,0x92200008=7,0x9220000c=9 PPC_RET=fn_8023B958=1,fn_8023B9D0=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=0x92400000 PPC_POKE=0x92000160=0x92100000,0x9210000c=4,0x92000164=0x92200000,0x92000168=0x92300000,0x92200000=1,0x92200004=2,0x92200008=7,0x9220000c=9 PPC_RET=fn_8023B958=1,fn_8023B9D0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=0x92400000 PPC_POKE=0x92000160=0x92100000,0x9210000c=4,0x92000164=0x92200000,0x92000168=0x92300000,0x92200000=1,0x92200004=2,0x92200008=7,0x9220000c=9 PPC_RET=fn_8023B958=1,fn_8023B9D0=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=0x92400000 PPC_POKE=0x92000160=0x92100000,0x9210000c=4,0x92000164=0x92200000,0x92000168=0x92300000,0x92200000=1,0x92200004=2,0x92200008=7,0x9220000c=9 PPC_RET=fn_8023B958=0
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
struct H { char pad[0xc]; U32 n; };
struct O { char pad[0x160]; GP(H) h; GP(S32) ids; GP(Vec3f) v; };
extern "C" int fn_8023B958(O*, int, unsigned char*);
extern "C" int fn_8023B9D0(O*, int);
extern "C" int fn_80251DF4(O* o, int a, Vec3f* d) {
    if (!o->h) return 0;
    unsigned char b[8];
    if (fn_8023B958(o, a, b)) {
        int id = fn_8023B9D0(o, b[0]);
        unsigned i = 0;
        unsigned n = o->h->n;
        if (i < n && id != o->ids[0]) {
            do {
                i++;
            } while (i < n && id != o->ids[i]);
        }
        if (i != o->h->n) {
            Vec3f* e = &o->v[i];
            Vec3f t = *e + *d;
            *e = t;
            Vec3f c = t;
            return 1;
        }
    }
    return 0;
}
