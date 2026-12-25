#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0x92320000,0x92320000=0x92610000,0x92320014=0,0x803C5E5C=0,0x803C5E60=0,0x926001fc=0x5c,0x926101fc=0x5c PPC_RET=fn_8020CAE0=1
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x803C5E5C=0,0x803C5E60=0,0x926001fc=3
// ppcdiff-run: PPC_POKE=0x80405778=0x92300000,0x9230002c=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404E04;   // meters HUD
extern GP(char) lbl_80405778;   // object lists
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

extern TypeId lbl_803C5E5C[];
int fn_8020CAE0(int);   // random index below n
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: push a random object of type lbl_803C5E5C in state 0x5c (list +0x2c), or 0.
extern "C" void fn_8001E840(char* a, void* b) {
    char* found[6];
    int n = 0;
    char* L = lbl_80405778;
    ListNode* it = F(ListNode*, L, 0x2c);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & lbl_803C5E5C[0].mask) == lbl_803C5E5C[0].value && F(int, o, 0x1fc) == 0x5c)
            found[n++] = o;
        if (it) it = it->next;
        else it = F(ListNode*, lbl_80405778, 0x2c);
    }
    char* r = 0;
    if (n) r = found[fn_8020CAE0(n)];
    fn_802AB564(a, b, (int)r);
}
