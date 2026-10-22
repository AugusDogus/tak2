#include "port/types.h"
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

extern TypeId lbl_803C5D9C[];
extern F32 lbl_803469F4[];
void fn_8023AF58(void*, float);
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: fn_8023AF58(o, 0) for every object of type lbl_803C5D9C (list +0x14).
extern "C" void fn_8001E954(void) {
    ListNode* n = F(ListNode*, lbl_80405778, 0x14);
    while (n) {
        char* o = n->obj;
        if (o && (F(unsigned, o, 0) & lbl_803C5D9C[0].mask) == lbl_803C5D9C[0].value)
            fn_8023AF58(o, lbl_803469F4[0]);
        char* L = lbl_80405778;
        if (n) n = n->next;
        else n = F(ListNode*, L, 0x14);
    }
}
