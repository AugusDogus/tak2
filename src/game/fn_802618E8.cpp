#include "port/types.h"
struct Nd { char pad[0x28]; GP(Nd) prev; GP(Nd) next; };
struct L { GP(Nd) head; GP(Nd) tail; S32 flag; S32 count; };
struct O { char pad[0x4dc]; L list; };
extern "C" {
void SoundDriver__UpdateLevelScopes(O*);
int SoundChannel__IsPlaying(Nd*);
void SoundChannel__Destroy(Nd*, int);
}
extern "C" void fn_802618E8(O* o)
{
    SoundDriver__UpdateLevelScopes(o);
    Nd* n = o->list.head;
    if (n) do {
        Nd* next = n->next;
        if (!SoundChannel__IsPlaying(n)) {
            L* l = &o->list;
            if (o->list.head == n) o->list.head = n->next; else n->prev->next = n->next;
            if (l->tail == n) l->tail = n->prev; else n->next->prev = n->prev;
            if (l->flag) {
                if (n) SoundChannel__Destroy(n, 3);
            } else {
                n->prev = 0;
                n->next = 0;
            }
            l->count--;
            if (n) SoundChannel__Destroy(n, 3);
        }
        n = next;
    } while (n);
}
