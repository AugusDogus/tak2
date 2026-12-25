#include "port/types.h"
struct Arr { GP(void) data; S32 count, cap; };
struct Mgr {
    char pad[0x480]; GP(void) slot[20]; S32 state[20]; char pad520[0x20];
    GP(Arr) arr[5]; S32 size[5]; char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr lbl_803D62B4;
int fn_8028D2FC(void*);
void fn_8028D47C(void*);
void fn_8028D5A4(void*);
void fn_802A0BC8(void*);
void fn_802A0B44(void*);
void fn_8028CFCC(int, Arr*);
void fn_80274C38(void*, int);
}
// size[i] = smallest power of two above the element count, 0 for an empty array
#define FIT(i) \
    if (lbl_803D62B4.arr[i]->count == 0) { \
        lbl_803D62B4.size[i] = 0; \
    } else { \
        lbl_803D62B4.size[i] = 1; \
        while (lbl_803D62B4.size[i] <= lbl_803D62B4.arr[i]->count) lbl_803D62B4.size[i] *= 2; \
    }
extern "C" void fn_8028CBB4(void* o)
{
    int id = fn_8028D2FC(o);
    if (id == 20) return;
    fn_8028D47C(o);
    fn_8028D5A4(o);
    fn_802A0BC8(o);
    fn_802A0B44(o);
    fn_8028CFCC(id, lbl_803D62B4.arr[0]);
    fn_8028CFCC(id, lbl_803D62B4.arr[1]);
    fn_8028CFCC(id, lbl_803D62B4.arr[2]);
    fn_8028CFCC(id, lbl_803D62B4.arr[3]);
    fn_8028CFCC(id, lbl_803D62B4.arr[4]);
    FIT(0)
    FIT(1)
    FIT(2)
    FIT(3)
    FIT(4)
    fn_80274C38(o, 0);
    lbl_803D62B4.slot[id] = 0;
    lbl_803D62B4.state[id] = 0;
}
