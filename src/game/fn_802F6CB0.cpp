// ppcdiff-plain: off random list and array counts loop past the step limit; steered destructor inputs below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x8100001c=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000008=4,0x82000100=0x83000000,0x82000104=0,0x82000108=0x83000100,0x81000008=0x84000000,0x84000000=0x84000100,0x84000004=2,0x84000100=0x85000000,0x84000104=0,0x81000020=1,0x82000010=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x8100001c=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000008=4,0x82000100=0x83000000,0x82000104=0,0x82000108=0x83000100,0x81000008=0x84000000,0x84000000=0x84000100,0x84000004=2,0x84000100=0x85000000,0x84000104=0,0x81000020=0,0x82000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x8100001c=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000008=4,0x82000100=0x83000000,0x82000104=0,0x82000108=0x83000100,0x81000008=0x84000000,0x84000000=0x84000100,0x84000004=2,0x84000100=0x85000000,0x84000104=0,0x81000020=1,0x82000010=1,0x82000000=0,0x82000004=0,0x81000008=0
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned int);
void fn_802F66F0(void*, int);
}
struct PList {
    GP(GP(void)) data;
    S32 count, cap, grow, clearOnFree;
};
struct Hd { GP(PList) l; S32 flag; };
struct Arr { GP(GP(char)) data; S32 count; };
extern "C" void fn_802F6CB0(char* o, int flag)
{
    Hd* h = (Hd*)(o + 0x1c);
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
                void* e = l->data[k];
                if (e)
                    fn_802F66F0(e, 3);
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
    Arr* a = F(GP(Arr), o, 8);
    if (a) {
        int cnt = a->count;
        int i = 0;
        int off = 0;
        if (i < cnt) {
            do {
                char* e = *(GP(char)*)((char*)(GP(char)*)F(GP(Arr), o, 8)->data + off);
                if (e)
                    delete[] e;
                i++;
                off += 4;
                a = F(GP(Arr), o, 8);
            } while (i < cnt);
        }
        if (a) {
            if (a->data)
                delete a->data;
            delete a;
        }
        F(GP(Arr), o, 8) = 0;
    }
    if (flag & 1)
        delete o;
}
