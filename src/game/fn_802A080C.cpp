#include "port/types.h"
struct L { S32 a; GP(L) next; char pad[0x44]; S32 r; };
extern "C" {
extern GP(L) lbl_803D7078[];
extern char lbl_803D70A4[];
void fn_802A0BC8(int);
void fn_802A0B44(int);
void fn_8026F9E0(void*);
void* memset(void*, int, unsigned);
}
extern "C" void fn_802A080C(void)
{
    fn_802A0BC8(0);
    fn_802A0B44(0);
    memset(lbl_803D70A4, 0, 0x28);
    L* p = lbl_803D7078[0];
    fn_8026F9E0((char*)p + 0x4c);
    for (; p; p = p->next) p->a = 0;
}
