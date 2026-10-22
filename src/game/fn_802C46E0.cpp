#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void* memset(void*, int, unsigned int);
struct E8 { char d[8]; ~E8() {} };
struct Ob { char pad[4]; virtual void D(int); };
struct PList {
    GP(GP(Ob)) data;
    S32 count, cap, grow, clearOnFree;
};
struct Hd { GP(PList) l; S32 flag; };
extern "C" void fn_802C46E0(char* o, int flag)
{
    if (F(void*, o, 0x38))
        delete[] F(char*, o, 0x38);
    if (F(void*, o, 0x30))
        delete[] F(char*, o, 0x30);
    E8* a = F(E8*, o, 0x34);
    Hd* h = (Hd*)(o + 0x20);
    delete[] a;
    if (h->flag) {
        unsigned n = h->l->count;
        unsigned i = 0;
        if (i < n) {
            do {
                PList* l = h->l;
                int k = i;
                i++;
                int c = l->count;
                while (k < 0)
                    k += c;
                while (k >= c)
                    k -= c;
                Ob* e = l->data[k];
                if (e)
                    e->D(3);
            } while (i < n);
        }
    }
    PList* l = h->l;
    if (l->clearOnFree && l->data)
        memset(l->data, 0, l->cap * 4);
    l->count = 0;
    l = h->l;
    if (l) {
        if (l->data)
            delete l->data;
        delete l;
    }
    if (flag & 1)
        delete o;
}
