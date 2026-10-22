#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { GP(Ent) prev; GP(Ent) next; };
struct Blocks { GP(GP(char)) data; S32 count; };
struct List { GP(Ent) head; GP(Ent) tail; S32 owns; S32 count; GP(Ent) free; S32 pad14; GP(Blocks) blocks; };
extern "C" {
extern char lbl_80368778[];
extern GP(char) lbl_80405788;
extern char lbl_80354D34[];
void fn_8025D4B0(char*, int, int);
void fn_8025CD2C(char*, char*);
void fn_80081634(Ent*, int);
void fn_801CA458(char*, int);
}
static inline Ent* PopHead(List* l)
{
    Ent* e = l->head;
    l->head = e->next;
    if (l->tail == e) l->tail = e->prev;
    else e->next->prev = e->prev;
    return e;
}
// Destructor: release the sound bank, return all entries to the pool, free the pool blocks,
// clear the list, then the base.
extern "C" void fn_80082D90(char* o, int flags)
{
    F(char*, o, 0x18) = lbl_80368778;
    fn_8025D4B0(lbl_80405788, F(int, o, 0x3c), 0);
    F(int, o, 0x3c) = 0;
    fn_8025CD2C(lbl_80405788, lbl_80354D34);
    List* l = &F(List, o, 0x1c);
    if (l->head) {
        int z = 0;
        do {
            Ent* e = PopHead(l);
            e->prev = (Ent*)z;
            e->next = (Ent*)z;
            l->count--;
            if (e) {
                fn_80081634(e, 2);
                e->prev = l->free;
                l->free = e;
            }
        } while (l->head);
    }
    if (l->blocks) {
        int n = l->blocks->count;
        for (int i = 0; i < n; i++)
            if (l->blocks->data[i]) delete[] l->blocks->data[i];
        Blocks* b = l->blocks;
        if (b) {
            if (b->data) delete b->data;
            delete b;
        }
        l->blocks = 0;
    }
    if (l->owns && l->head) {
        do {
            Ent* e = PopHead(l);
            if (l->owns) {
                if (e) fn_80081634(e, 3);
            } else {
                e->next = 0;
                e->prev = 0;
            }
            l->count--;
        } while (l->head);
    }
    fn_801CA458(o, flags);
}
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,a1+0x20=0x92610000,a1+0x28=2,a1+0x2c=0,a1+0x24=1,a1+0x34=0x92700000,0x92700004=2,0x92700000=0x92710000,0x92710000=0x92720000,0x92710004=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,a1+0x20=0x92610000,a1+0x28=2,a1+0x2c=0,a1+0x24=0,a1+0x34=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x24=1,a1+0x34=0x92700000,0x92700004=0,0x92700000=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x34=0
