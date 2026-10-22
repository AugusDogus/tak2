#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { GP(Ent) prev; GP(Ent) next; };
struct List { GP(Ent) head; GP(Ent) tail; S32 pad8; S32 count; GP(Ent) free; };
extern "C" {
extern F32 lbl_803D5278[];
int fn_800816B0(Ent*, float);
void fn_80081634(Ent*, int);
void fn_8008338C(char*);
void fn_8008308C(char*);
}
// Update every entry by the frame time; finished ones are unlinked, destroyed and pooled; then
// spawn new ones and cap the count (owns its literal).
extern "C" void fn_80082F7C(char* o)
{
    float dt = lbl_803D5278[0];
    float a = __builtin_fabs(dt);
    if (a < 1.0e-7f) return;
    for (Ent* c = F(Ent*, o, 0x1c); c; ) {
        Ent* e = c;
        c = c->next;
        if (!fn_800816B0(e, dt)) {
            List* l = &F(List, o, 0x1c);
            if (l->head == e) l->head = e->next;
            else e->prev->next = e->next;
            if (l->tail == e) l->tail = e->prev;
            else e->next->prev = e->prev;
            e->prev = 0;
            e->next = 0;
            l->count--;
            if (e) {
                fn_80081634(e, 2);
                e->prev = l->free;
                l->free = e;
            }
        }
    }
    fn_8008338C(o);
    fn_8008308C(o);
}
