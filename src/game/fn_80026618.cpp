#include "port/types.h"
#include "game/array.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern GP(char) lbl_80405778;
extern TypeId lbl_803C5D1C[];
extern char lbl_8034722C[];   // "strParent"
int fn_802AB650(void*, void*);
const char* fn_802ABB4C(void*, int, const char*, S32*);
int fn_80190C20(const char*, const char*);   // strcmp
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script (array): append every type 5D1C object in state 0x3f/0x40 whose "strParent" names the
// caller's model, from both object lists (+0x2c, +0x20); push how many were found.
extern "C" void fn_80026618(char* a, void* b) {
    Array<GP(void)>* arr = (Array<GP(void)>*)fn_802AB650(a, b);
    int n = 0;
    int t1;
    void* e1;
    int t2;
    void* e2;
    ListNode* it = F(ListNode*, lbl_80405778, 0x2c);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].value) {
            int st = F(int, o, 0x1fc);
            if (st == 0x3f) goto ok1;
            if (st == 0x40) {
            ok1:
                char* self = F(char*, a, 0xc8);
                const char* par = fn_802ABB4C(F(void*, o, 0x80), 3, lbl_8034722C, &t1);
                if (fn_80190C20(F(char*, self, 0x80) + 0xd0, par) == 0) {
                    e1 = o;
                    arr->Add(e1);
                    n++;
                }
            }
        }
        char* L = lbl_80405778;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x2c);
    }
    it = F(ListNode*, lbl_80405778, 0x20);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].value) {
            int st = F(int, o, 0x1fc);
            if (st == 0x3f) goto ok2;
            if (st == 0x40) {
            ok2:
                char* self = F(char*, a, 0xc8);
                const char* par = fn_802ABB4C(F(void*, o, 0x80), 3, lbl_8034722C, &t2);
                if (fn_80190C20(F(char*, self, 0x80) + 0xd0, par) == 0) {
                    e2 = o;
                    arr->Add(e2);
                    n++;
                }
            }
        }
        char* L = lbl_80405778;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x20);
    }
    fn_802AB564(a, b, n);
}
