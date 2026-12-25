#include "port/types.h"
#include "game/vtab.h"
extern "C" { void* fn_8026A630(int a); void* fn_8026A5C4(void* a, void* b); int fn_80264840(void* a); void SoundGroup__ReleaseVoice(void* o, void* a); void fn_80268844(void* a, void* b); }
struct N { char pad[0x4c]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct Ob { char pad[0x48]; L l; char pad2[0x64 - 0x58]; VS1(f0) virtual N* s1(); };
extern "C" N* SoundGroup__CreateVoice(Ob* o, int a) {
    N* n = o->s1();
    if (!n) return 0;
    void* r = fn_8026A5C4(fn_8026A630(4), n);
    fn_80264840((void*)a);
    if (!r) {
        SoundGroup__ReleaseVoice(o, n);
        return 0;
    }
    fn_80268844(n, r);
    L* l = &o->l;
    N* h = l->head;
    if (h == 0) {
        l->tail = n; l->head = n;
        n->next = h; n->prev = h;
    } else {
        n->next = 0;
        n->prev = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->count = l->count + 1;
    return n;
}
