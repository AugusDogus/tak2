#include "port/types.h"
struct E { char pad[0x18]; virtual void D(int); };
struct O {
    GP(void) vp;
    char pad[8];
    GP(void) pc;
    GP(void) p10;
    GP(char) p14;
    GP(E) p18;
    GP(void) p1c;
    GP(void) p20;
    GP(void) p24;
};
extern "C" {
extern char lbl_80384488[];
extern char lbl_80384500[];
void fn_80281074(O*);
void Heap_DeleteArray(void*);
void SwooshStreak__DestroyResource(void*, int);
void __builtin_delete(void*);
}
extern "C" void SecondaryModel__Destroy(O* o, int a) {
    o->vp = lbl_80384488;
    fn_80281074(o);
    if (o->p24) Heap_DeleteArray(o->p24);
    if (o->p20) Heap_DeleteArray(o->p20);
    if (o->p1c) Heap_DeleteArray(o->p1c);
    if (o->pc) Heap_DeleteArray(o->pc);
    if (o->p10) Heap_DeleteArray(o->p10);
    if (o->p18) {
        E* e = (E*)((char*)o->p18 + *(S32*)((char*)o->p18 - 8) * 0x1c);
        if ((E*)o->p18 != e) {
            do {
                e = (E*)((char*)e - 0x1c);
                e->D(0);
            } while ((E*)o->p18 != e);
        }
        Heap_DeleteArray((char*)o->p18 - 8);
    }
    if (o->p14) {
        char* e = o->p14 + *(S32*)(o->p14 - 8) * 4;
        if (o->p14 != e) {
            do {
                e = e - 4;
                SwooshStreak__DestroyResource(e, 0);
            } while (o->p14 != e);
        }
        Heap_DeleteArray(o->p14 - 8);
    }
    o->vp = lbl_80384500;
    if (a & 1) __builtin_delete(o);
}
