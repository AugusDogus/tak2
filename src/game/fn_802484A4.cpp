#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Lst { GP(char) head; GP(char) tail; };
extern "C" {
extern U32 lbl_80405BD0[1];
int fn_80259998(void*);
char* fn_80259990(void*);
void fn_8023E5B8(void*, int, void*);
void fn_8023E690(void*, void*);
void fn_80248804(void*, void*, GP(char)*, int, void*);
int fn_80248928(void*, void*, void*, GP(char)*, int, void*);
void fn_80248BDC(void*, void*, GP(char)*, int);
}
static inline void Unlink(Lst* l, char* n)
{
    if (l->head == n)
        l->head = F(char*, n, 0x44);
    else
        F(char*, F(char*, n, 0x48), 0x44) = F(char*, n, 0x44);
    if (l->tail == n)
        l->tail = F(char*, n, 0x48);
    else
        F(char*, F(char*, n, 0x44), 0x48) = F(char*, n, 0x48);
    F(int, n, 0x44) = 0;
    F(int, n, 0x48) = 0;
}
extern "C" void fn_802484A4(char* o, Lst* src, int mode)
{
    struct { char* head; char* tail; char* cur; } LL;
    LL.head = 0;
    LL.tail = 0;
    LL.cur = 0;
    Lst* ll = (Lst*)&LL;
    char* n = 0;
    char* m;
    while (1) {
        n = src->head;
        if (n) {
            src->head = F(char*, n, 0x44);
            if (src->tail == n)
                src->tail = F(char*, n, 0x48);
            else
                F(char*, F(char*, n, 0x44), 0x48) = F(char*, n, 0x48);
            F(int, n, 0x44) = 0;
            F(int, n, 0x48) = 0;
        }
        m = n;
        if (!m)
            break;
        int kind = (F(unsigned, F(char*, m, 0), 0x10) & lbl_80405BD0[0]) != 0;
        if (kind) {
            int empty = fn_80259998(ll);
            if (empty) {
                ll->tail = m;
                LL.head = m;
                F(int, m, 0x48) = 0;
                F(int, m, 0x44) = 0;
            } else {
                F(int, m, 0x44) = empty;
                F(char*, m, 0x48) = ll->tail;
                F(char*, ll->tail, 0x44) = m;
                ll->tail = m;
            }
        } else {
            if (F(int, m, 0x40) != mode) {
                fn_8023E5B8(m, mode, LL.cur);
                F(int, m, 0x40) = mode;
            } else if (F(char*, m, 0x10) != LL.cur)
                fn_8023E690(m, LL.cur);
            LL.cur = n;
            if (F(void*, n, 0x28))
                fn_80248804(o, F(void*, n, 0x28), &LL.cur, mode, ll);
        }
    }
    m = LL.head;
    while (m) {
        char* next;
        if (F(void*, m, 0x28)) {
            if (fn_80248928(o, F(void*, m, 0), F(void*, m, 0x28), &LL.cur, mode, ll)) {
                char* d = m;
                if (m)
                    next = F(char*, m, 0x44);
                else
                    next = LL.head;
                if (d) {
                    if (LL.head == d)
                        LL.head = F(char*, d, 0x44);
                    else
                        F(char*, F(char*, d, 0x48), 0x44) = F(char*, d, 0x44);
                    if (ll->tail == d)
                        ll->tail = F(char*, d, 0x48);
                    else
                        F(char*, F(char*, d, 0x44), 0x48) = F(char*, d, 0x48);
                    F(int, d, 0x44) = 0;
                    F(int, d, 0x48) = 0;
                }
            } else {
                if (m)
                    next = F(char*, m, 0x44);
                else
                    next = LL.head;
            }
        } else {
            if (m)
                next = F(char*, m, 0x44);
            else
                next = LL.head;
        }
        m = next;
    }
    while ((n = LL.head) != 0) {
        if (F(int, n, 0x40) != mode) {
            fn_8023E5B8(n, mode, LL.cur);
            F(int, n, 0x40) = mode;
        } else if (F(char*, n, 0x10) != LL.cur)
            fn_8023E690(n, LL.cur);
        LL.cur = n;
        if (F(void*, n, 0x28))
            fn_80248BDC(o, F(void*, n, 0x28), &LL.cur, mode);
        LL.head = F(char*, n, 0x44);
        if (ll->tail == n)
            ll->tail = F(char*, n, 0x48);
        else
            F(char*, F(char*, n, 0x44), 0x48) = F(char*, n, 0x48);
        F(int, n, 0x48) = 0;
        F(int, n, 0x44) = 0;
    }
    while (fn_80259990(ll)) {
        char* x = fn_80259990(ll);
        if (!x)
            continue;
        Unlink(ll, x);
    }
}
