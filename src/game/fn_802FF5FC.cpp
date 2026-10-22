#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
struct E { char pad[0x28]; virtual void D(int); virtual int S1(float, float, float); };
struct PList {
    GP(GP(E)) data;
    S32 count, cap, grow, clearOnFree;
    E* Get(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data[i];
    }
    GP(E)* Slot(int i)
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
struct Host { char pad[0xe0]; GP(PList) l; S32 flag; F32 f8, fc; };
extern "C" void fn_802FF5FC(Host* h, float dt)
{
    float a = h->f8 * dt;
    float b = h->fc * dt;
    for (int i = h->l->count - 1; i >= 0; i--) {
        E* e = h->l->Get(i);
        if (e->S1(dt, a, b)) {
            if (h->flag) {
                GP(E)* p = h->l->Slot(i);
                if (p) {
                    E* x = *p;
                    if (x)
                        x->D(3);
                }
            }
            h->l->RemoveAt(i);
        }
    }
}
