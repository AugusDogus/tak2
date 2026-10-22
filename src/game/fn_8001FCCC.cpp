#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80405778;
extern S32 lbl_803A150C[];   // player colours
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);                 // new
int fn_8018E650(char*, const char*, ...);     // sprintf

extern TypeId lbl_803C5E8C[];
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: count active objects of type lbl_803C5E8C not in state 5.
extern "C" void fn_8001FCCC(char* a, void* b) {
    int n = 0;
    for (ListNode* it = F(ListNode*, lbl_80405778, 0x14); it; it = it->next) {
        char* o = it->obj;
        if (F(int, o, 0x94) && (F(unsigned, o, 0) & lbl_803C5E8C[0].mask) == lbl_803C5E8C[0].value &&
            F(int, o, 0x928) != 5)
            n++;
    }
    fn_802AB564(a, b, n);
}
