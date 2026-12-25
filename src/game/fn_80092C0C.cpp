#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80369E98[], lbl_80369E78[], lbl_80369DA8[], CFighter__vtable[];   // vtables
void* memset(void*, int, unsigned long);
void fn_80086274(char* v, int flags);
void Heap_Delete(void*);                 // operator delete
void CMover__dtor(char*, int);            // base destructor
int ParticleEmitter_Kill(void*);
}
struct Owner { char pad[0x48]; VS1(a) virtual S32 State(); };
struct Slot { char pad[0x50]; VS2(a) virtual void Detach(char* from, Slot* self); };
struct Part { char pad[0x30]; VS6(a) virtual void Destroy(S32 how); };
struct Ring { GP(GP(Part)) data; S32 count; S32 cap; S32 pad; S32 clear; GP(Part)& operator[](S32 idx) { S32 cnt = count; while (idx < 0) idx += cnt; while (idx >= cnt) idx -= cnt; return data[idx]; } };
static inline U32 Count() { return 0x6a; }
// Destructor of the big actor class (o): restores its four vtables, frees the handle +0x7ac, detaches each of
// the 0x6a slots (+0x5d0) whose owner reports state 1, destroys every part of the ring +0x7a4 (when +0x7a8 is
// set), empties and frees the ring, destroys the member at +0x5cc and runs the base destructor with the flags.
extern "C" void CFighter__dtor(char* o, int flags)
{
    F(GP(char), o, 0x190) = lbl_80369E98;
    F(GP(char), o, 0x1ac) = lbl_80369E78;
    F(GP(char), o, 0x4ac) = lbl_80369DA8;
    F(GP(char), o, 0x30) = CFighter__vtable;
    if (F(GP(char), o, 0x7ac) != 0) {
        ParticleEmitter_Kill(F(GP(char), o, 0x7ac));
        F(GP(char), o, 0x7ac) = 0;
    }
    for (U32 i = 0; i < Count(); i++) {
        Slot* e = i > 0x69 ? (Slot*)0 : (Slot*)F(GP(Slot), o, 0x5d0 + i * 4);
        if (e != 0 && F(GP(Owner), e, 0)->State() == 1) e->Detach(o, e);
    }
    char* a = o + 0x7a4;
    if (F(S32, a, 4) != 0) {
        U32 n = (U32)F(GP(Ring), o, 0x7a4)->count;
        for (U32 i = 0; i < n; i++) {
            Part* p = (*F(GP(Ring), a, 0))[(S32)i];
            if (p != 0) p->Destroy(3);
        }
    }
    Ring* r = F(GP(Ring), a, 0);
    if (r->clear != 0 && r->data != 0) memset((void*)r->data, 0, (U32)r->cap << 2);
    r->count = 0;
    r = F(GP(Ring), a, 0);
    if (r != 0) {
        if (r->data != 0) Heap_Delete((void*)r->data);
        Heap_Delete(r);
    }
    fn_80086274(o + 0x5cc, 2);
    CMover__dtor(o, flags);
}
