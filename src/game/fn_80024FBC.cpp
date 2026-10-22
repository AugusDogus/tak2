#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8023AF58(void*, float);

extern GP(char) lbl_80405778;
extern TypeId lbl_803C5E8C[];
extern F32 lbl_803471AC[];
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: fn_8023AF58(o, 0) for every object of type lbl_803C5E8C with +0x864 == 1.
extern "C" void fn_80024FBC(void) {
    ListNode* n = F(ListNode*, lbl_80405778, 0x2c);
    while (n) {
        char* o = n->obj;
        if ((F(unsigned, o, 0) & lbl_803C5E8C[0].mask) == lbl_803C5E8C[0].value && F(int, o, 0x864) == 1)
            fn_8023AF58(o, lbl_803471AC[0]);
        char* L = lbl_80405778;
        if (n) n = n->next;
        else n = F(ListNode*, L, 0x2c);
    }
}
