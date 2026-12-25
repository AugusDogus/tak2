#include "port/types.h"
extern "C" { void* fn_80261F80(int a, void* o); void* Heap_New(unsigned n); void* fn_80262950(void* m, void* o, void* a); void SoundDriver__ReleaseAxVoice(int a, void* b); int fn_8026B48C(void* a, int b); void SoundDriver__LinkActiveChannel(int a, void* n); extern S32 lbl_804070A8; }
struct N { char pad[0x28]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { GP(S32) p0; char pad[0x50]; L l; };
extern "C" N* SoundChannel__Create(O* o) {
    void* a = fn_80261F80(*o->p0, o);
    if (!a) return 0;
    N* n = (N*)fn_80262950(Heap_New(0x30), o, a);
    if (!n) {
        SoundDriver__ReleaseAxVoice(*o->p0, a);
        return 0;
    }
    int r = fn_8026B48C((char*)o + 4, lbl_804070A8);
    if (r) SoundDriver__LinkActiveChannel((int)*(GP(S32)*)o, n);
    else {
        L* l = &o->l;
        N* h = l->head;
        if (h == 0) {
            l->tail = n; l->head = n;
            n->next = (N*)r; n->prev = (N*)r;
        } else {
            n->next = h;
            n->prev = (N*)r;
            l->head->prev = n;
            l->head = n;
        }
        l->count = l->count + 1;
    }
    return n;
}
