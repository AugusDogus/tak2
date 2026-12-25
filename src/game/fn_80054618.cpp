#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=0,0x9260000c=0,a1+0x16c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=0,0x9260000c=0,a1+0x16c=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=0,0x9260000c=1,a1+0x16c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=0,0x9260000c=1,a1+0x16c=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=1,0x9260000c=0,a1+0x16c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=1,0x9260000c=0,a1+0x16c=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=1,0x9260000c=1,a1+0x16c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_POKE=a1+0=0x92600000,a1+0x98=1,a1+0x100=1,0x9260000c=1,a1+0x16c=5
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Btn { S32 a, b; };
struct Pad { S32 id; Btn btn[26]; S32 Held(int m) { return btn[m].a; } };
struct Rec {
    GP(Pad) pad;
    char p4[0x98 - 4];
    S32 map[26];
    S32 latched[26];
    S32 x168[26];
    int Map(int i) { return map[i]; }
};
// Whether logical button i is held; raw, or filtered by the latch tables.
extern "C" int fn_80054618(Rec* r, int i, int raw) {
    if (!r->pad) return 0;
    if (raw) return r->pad->Held(r->Map(i));
    if (r->latched[i]) {
        int m = r->map[i];
        int res = 0;
        if (r->pad->Held(m) && r->x168[m]) res = 1;
        return res;
    } else {
        int m = r->map[i];
        int res = 0;
        if (r->pad->Held(m)) res = r->x168[m] == 0;
        return res;
    }
}
