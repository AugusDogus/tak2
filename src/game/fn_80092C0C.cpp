// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920007a8=1,0x920007a4=0x92100000,0x92100004=3,0x92100000=0x92200000,0x92200004=0,0x92100010=1,0x92100008=4 PPC_VRET=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920007a8=1,0x920007a4=0x92100000,0x92100004=2,0x92100000=0x92200000,0x92100010=0,0x920005d4=0,0x920007ac=0 PPC_VRET=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920007a8=0,0x920007a4=0x92100000,0x92100004=2,0x92100000=0,0x92100010=1 PPC_VRET=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920007a8=0,0x920007a4=0
// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the ring count is random; the runs build the ring
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80369E98[], lbl_80369E78[], lbl_80369DA8[], lbl_80369F40[];   // vtables
void* memset(void*, int, unsigned long);
void fn_80086274(char* v, int flags);
void fn_801BB9E0(void*);                 // operator delete
void fn_801E44C8(char*, int);            // base destructor
void fn_80294BF0(void*);
}
struct Owner { char pad[0x48]; VS1(a) virtual S32 State(); };
struct Slot { char pad[0x50]; VS2(a) virtual void Detach(char* from, Slot* self); };
struct Part { char pad[0x30]; VS6(a) virtual void Destroy(S32 how); };
struct Ring { GP(GP(Part)) data; S32 count; S32 cap; S32 pad; S32 clear; GP(Part)& operator[](S32 idx) { S32 cnt = count; while (idx < 0) idx += cnt; while (idx >= cnt) idx -= cnt; return data[idx]; } };
static inline U32 Count() { return 0x6a; }
// Destructor of the big actor class (o): restores its four vtables, frees the handle +0x7ac, detaches each of
// the 0x6a slots (+0x5d0) whose owner reports state 1, destroys every part of the ring +0x7a4 (when +0x7a8 is
// set), empties and frees the ring, destroys the member at +0x5cc and runs the base destructor with the flags.
extern "C" void fn_80092C0C(char* o, int flags)
{
    F(GP(char), o, 0x190) = lbl_80369E98;
    F(GP(char), o, 0x1ac) = lbl_80369E78;
    F(GP(char), o, 0x4ac) = lbl_80369DA8;
    F(GP(char), o, 0x30) = lbl_80369F40;
    if (F(GP(char), o, 0x7ac) != 0) {
        fn_80294BF0(F(GP(char), o, 0x7ac));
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
        if (r->data != 0) fn_801BB9E0((void*)r->data);
        fn_801BB9E0(r);
    }
    fn_80086274(o + 0x5cc, 2);
    fn_801E44C8(o, flags);
}
