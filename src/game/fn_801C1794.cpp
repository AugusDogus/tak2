// ppcdiff-plain: off the stubbed fn_801C1C1C does not add the element, so the ring count stays 0 and Get(0) never ends; the steered runs set the count the real add leaves
// ppcdiff-run: PPC_AFTER=fn_801C1C1C:a1+8>+4=1
// ppcdiff-run: PPC_AFTER=fn_801C1C1C:a1+8>+4=3 PPC_FEWVALS=3
#include "port/types.h"
extern "C" {
extern char lbl_8037A3D8[];
extern S32 lbl_803A6B4C[];               // default table (10 x 16 bytes)
char* fn_801C5EF8(char*, const char*, int, int);
char* fn_801C63AC(char*);
void fn_801C1C1C(void*, char*);
}
inline void* operator new(unsigned, void* p) { return p; }
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 a;
    S32 b;
    Ring(int c, int g, int z) { data = PORT_NEW_ARR(S32, c); cap = c; grow = g; count = z; a = z; b = z; }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    RingRef(int c, int g, int z, int one) { r = new Ring(c, g, z); owns = one; r->b = one; }
    S32& Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        if (n <= i) {
            do i -= n; while (i >= n);
        }
        return q->data[i];
    }
};
struct Entry { S32 w[4]; };
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
    S32 s14;
    S32 s18;
    GP(Entry) table;
    S32 tableCount;
    S32 s24;
};
// Manager ctor: a 300-entry ring of elements (+8), the first element made from lbl_8037A3D8,
// current entry, and a copy of the 10-entry default table (+0x1c).
extern "C" Mgr* fn_801C1794(Mgr* o)
{
    new (&o->ring) RingRef(300, 4, 0, 1);
    o->cur = 0;
    o->on = 1;
    char* e = fn_801C5EF8((char*)operator new(0x34), lbl_8037A3D8, 1, 0x3c);
    fn_801C63AC(e);
    fn_801C1C1C(o, e);
    o->sel = o->ring.Get(0);
    o->s14 = 0;
    o->s18 = 0;
    o->tableCount = 10;
    o->table = new Entry[10];
    for (int i = 0; i < o->tableCount; i++) o->table[i] = ((Entry*)lbl_803A6B4C)[i];
    o->s24 = 0;
    return o;
}
