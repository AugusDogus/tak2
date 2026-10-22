#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=0x92000010=0x92100000,0x92100000=0x92200000,0x92100004=10,0x92100008=10,0x9210000c=4,0x92100010=0,0x92100014=0,0x92200000=0x92300000,0x92300048=0x40a00000,0x92200004=0x92300100,0x92300148=0x40400000,0x92200008=0x92300200,0x92300248=0x40e00000,0x9220000c=0x92300300,0x92300348=0x3fc00000,0x92200010=0x92300400,0x92300448=0x41100000,0x92200014=0x92300500,0x92300548=0x40000000,0x92200018=0x92300600,0x92300648=0x41000000,0x9220001c=0x92300700,0x92300748=0x40c00000,0x92200020=0x92300800,0x92300848=0x40800000,0x92200024=0x92300900,0x92300948=0x3f000000,0x92400048=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=0x92000010=0x92100000,0x92100000=0x92200000,0x92100004=10,0x92100008=10,0x9210000c=4,0x92100010=0,0x92100014=0,0x92200000=0x92300000,0x92300048=0x40a00000,0x92200004=0x92300100,0x92300148=0x40400000,0x92200008=0x92300200,0x92300248=0x40e00000,0x9220000c=0x92300300,0x92300348=0x3fc00000,0x92200010=0x92300400,0x92300448=0x41100000,0x92200014=0x92300500,0x92300548=0x40000000,0x92200018=0x92300600,0x92300648=0x41000000,0x9220001c=0x92300700,0x92300748=0x40c00000,0x92200020=0x92300800,0x92300848=0x40800000,0x92200024=0x92300900,0x92300948=0x3f000000,0x92400048=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=0x92000010=0x92100000,0x92100000=0x92200000,0x92100004=3,0x92100008=10,0x9210000c=4,0x92100010=1,0x92100014=0,0x92200000=0x92300000,0x92300048=0x40a00000,0x92200004=0x92300100,0x92300148=0x40400000,0x92200008=0x92300200,0x92300248=0x40e00000,0x9220000c=0x92300300,0x92300348=0x3fc00000,0x92200010=0x92300400,0x92300448=0x41100000,0x92200014=0x92300500,0x92300548=0x40000000,0x92200018=0x92300600,0x92300648=0x41000000,0x9220001c=0x92300700,0x92300748=0x40c00000,0x92200020=0x92300800,0x92300848=0x40800000,0x92200024=0x92300900,0x92300948=0x3f000000,0x92400048=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/array.h"
extern "C" { void fn_803042D4(void* p, int f); void fn_80305134(void* a, void* b); }
struct Item { char pad[0x48]; F32 v; };
typedef Array<GP(Item)> IA;
struct O { char pad[0x10]; GP(IA) list; };
extern "C" void fn_802FFFB0(O* o, Item* it) {
    IA* a = o->list;
    int n = a->count;
    if (n == 10) {
        float best = it->v;
        Item* cand = it;
        int bi;
        for (int i = 0; i < n; i++) {
            int k = i;
            while (k < 0) k += 10;
            Item* e;
            while (k >= 10) k -= 10;
            e = a->data[k];
            if (e->v < best) { best = e->v; cand = e; bi = i; }
        }
        if (cand == it) {
            if (it) fn_803042D4(it, 3);
            return;
        }
        IA* l = o->list;
        if (l->count) {
            int k = bi; int c = l->count;
            while (k < 0) k += c;
            GP(Item)* d = l->data;
            while (k >= c) k -= c;
            GP(Item)* slot = d + k;
            if (slot) if (*slot) fn_803042D4(*slot, 3);
        }
        l = o->list;
        int idx = bi;
        if (idx < 0) idx = l->count - 1;
        else if (idx >= l->count) goto add;
        {
            GP(Item)* at = l->data + idx;
            int rest = l->count - (idx + 1);
            if (rest > 0) memmove(at, at + 1, rest * 4);
            l->count = l->count - 1;
            if (l->clearOnFree) memset(l->data + l->count, 0, 4);
        }
    }
add:
    {
        IA* l = o->list;
        Item* tmp = it;
        l->Insert(l->count, tmp);
    }
    fn_80305134(it, o);
}
