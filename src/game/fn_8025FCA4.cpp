#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
struct El { char pad[0xc]; };
struct Item { char pad[4]; S32 n; };
struct Child { char pad[0xc]; VS1(a) virtual void S1(); virtual void S2(int); };
struct PList {
    GP(GP(Item)) data;
    S32 count, cap, grow, clearOnFree;
    GP(Item)& Get(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data[i];
    }
    GP(Child)* Slot(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return (GP(Child)*)data + i;
    }
    void RemoveAt(int i)
    {
        if (i >= 0) {
            if (i < count) goto ok;
            return;
        }
        i = count - 1;
    ok:
        GP(Item)* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * 4);
        count--;
        if (clearOnFree)
            memset(data + count, 0, 4);
    }
};
struct Host {
    GP(PList) l; S32 flag; char pad[0x58];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS1(f) virtual void S40(Item*);
};
extern "C" void fn_8025FCA4(Host* h)
{
    for (int i = h->l->count - 1; i >= 0; i--) {
        Item* it = h->l->Get(i);
        if (it->n == 0)
            return;
        h->S40(it);
        if (h->flag) {
            GP(Child)* p = h->l->Slot(i);
            if (p) {
                Child* c = *p;
                if (c)
                    c->S2(3);
            }
        }
        h->l->RemoveAt(i);
    }
}
