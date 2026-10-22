#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8023E000=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Arr { GP(GP(char)) data; S32 count; S32 cap; S32 grow; S32 clr; };
extern "C" {
extern GP(char) lbl_80405750;
extern GP(char) lbl_80405778;
int fn_8023E000(char*, int, char*);
void fn_80246D68(char*, int);
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
extern "C" void fn_80254B64(char* o, int id)
{
    fn_8023E000(o + 0x2c, id, o + 0x20);
    if (fn_8023E000(o + 0x5c, id, o + 0x50) != 0)
        return;
    fn_8023E000(o + 0x44, id, o + 0x38);
    fn_80246D68(lbl_80405778 + 0x80, id);
    char* w = F(char*, lbl_80405750, 0x10e4);
    for (int i = 0; i < F(Arr*, w, 0x50)->count; i++) {
        Arr* a = F(Arr*, w, 0x50);
        int n = a->count;
        int k = i;
        if (i < 0) {
            do k += n; while (k < 0);
        }
        GP(char)* d = a->data;
        if (k >= n) {
            do k -= n; while (k >= n);
        }
        char* node = d[k];
        if (F(int, node, 0x14) != id)
            continue;
        char* p = F(char*, node, 0x10);
        if (p) {
            char* l = p + 0x10;
            if (F(char*, p, 0x10) == node)
                F(char*, p, 0x10) = F(char*, node, 0x1c);
            else
                F(char*, F(char*, node, 0x18), 0x1c) = F(char*, node, 0x1c);
            if (F(char*, l, 4) == node)
                F(char*, l, 4) = F(char*, node, 0x18);
            else
                F(char*, F(char*, node, 0x1c), 0x18) = F(char*, node, 0x18);
            F(int, node, 0x18) = 0;
            F(int, node, 0x1c) = 0;
            F(int, l, 0xc) = F(int, l, 0xc) - 1;
            F(int, node, 0x10) = 0;
        }
        if (node) {
            F(char*, node, 0) = F(char*, w, 0x40);
            F(char*, w, 0x40) = node;
        }
        GP(Arr)* pa = (GP(Arr)*)(w + 0x50);
        if (F(int, w, 0x54) != 0) {   // the original tests the word after the array pointer (w+0x54), not the count behind it
            Arr* b = *pa;
            int n2 = b->count;
            int k2 = i;
            if (i < 0) {
                do k2 += n2; while (k2 < 0);
            }
            GP(char)* d2 = b->data;
            if (k2 >= n2) {
                do k2 -= n2; while (k2 >= n2);
            }
            if (d2 + k2)
                delete d2[k2];
        }
        Arr* r = *pa;
        int j = i;
        if (i < 0)
            j = r->count - 1;
        else if (!(i < r->count))
            return;
        GP(char)* dd = r->data;
        int rest = r->count - (j + 1);
        if (rest > 0)
            memmove(dd + j, dd + j + 1, rest * 4);
        int c = r->count - 1;
        r->count = c;
        if (r->clr)
            memset(r->data + c, 0, 4);
        return;
    }
}
