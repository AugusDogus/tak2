#include "port/types.h"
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
