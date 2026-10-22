#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
extern const F32 lbl_8038AC84[];
void fn_8030518C(void*, float);
void fn_803042D4(void*, int);
}
struct Item { char pad[0x48]; F32 t; };
struct PList {
    GP(GP(Item)) data;
    S32 count, cap, grow, clearOnFree;
    Item* Get(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data[i];
    }
    GP(Item)* Slot(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data + i;
    }
    void RemoveAt(int i)
    {
        if (i < 0)
            i = count - 1;
        else if (i >= count)
            return;
        int tail = count - (i + 1);
        if (tail > 0)
            memmove(data + i, data + i + 1, tail * 4);
        count--;
        if (clearOnFree)
            memset(data + count, 0, 4);
    }
};
struct Host { char pad[0x10]; GP(PList) l; S32 flag; };
extern "C" void fn_802FF800(Host* h, float dt)
{
    for (int i = h->l->count - 1; i >= 0; i--) {
        Item* e = h->l->Get(i);
        fn_8030518C(e, dt);
        if (!(e->t > lbl_8038AC84[0]))
            continue;
        e->t = e->t - dt;
        if (e->t > lbl_8038AC84[0])
            continue;
        if (h->flag) {
            GP(Item)* p = h->l->Slot(i);
            if (p) {
                Item* x = *p;
                if (x)
                    fn_803042D4(x, 3);
            }
        }
        h->l->RemoveAt(i);
    }
}
