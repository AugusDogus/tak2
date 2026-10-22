#include "port/types.h"
extern "C" {
extern const F32 lbl_8038A1C4[];
extern const F32 lbl_8038A1C8[];
extern const F32 lbl_8038A1CC[];
extern const F32 lbl_8038A1D0[];
extern const F32 lbl_8038A1D4[];
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
extern "C" void* __builtin_new(unsigned);
extern "C" void* __builtin_vec_new(unsigned);
struct PList {
    GP(GP(char)) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Add(char* const& v)
    {
        int i = count;
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd)
                return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data)
                    delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree)
                memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
        return 1;
    }
};
struct Pool { GP(char) freeh; S32 n; GP(PList) l; S32 z; };
struct O { S32 a0; F32 f4, f8, fc; S32 f10; F32 f14, f18, f1c, f20, f24; S16 s28; char p2a[6]; S16 s30; S32 w34, w38, w3c, w40; Pool p; };
extern "C" O* fn_802EA7DC(O* o, int arg)
{
    int zero = 0;
    o->w38 = zero;
    o->w34 = zero;
    o->w40 = zero;
    o->w3c = zero;
    Pool* l = &o->p;
    l->n = 0x10;
    l->freeh = (char*)zero;
    l->z = zero;
    PList* p;
    if (l->n == 0) {
        p = (PList*)__builtin_new(0x18);
        int one = 1;
        p->data = (GP(char)*)__builtin_vec_new(4);
        p->cap = one;
        p->f14 = zero;
        p->count = zero;
        p->grow = zero;
    } else {
        p = (PList*)__builtin_new(0x18);
        int eight = 8;
        p->data = (GP(char)*)__builtin_vec_new(0x20);
        int four = 4;
        p->cap = eight;
        p->grow = four;
        p->f14 = zero;
        p->count = zero;
    }
    p->clearOnFree = zero;
    l->l = p;
    char* blk = (char*)__builtin_vec_new(0x2000);
    if (blk) {
        if (l->l->Add(blk)) {
            char* first = 0;
            char* last = 0;
            char* c = blk;
            int k = 0;
            for (int n = 0x20; n; n--) {
                if (k == 0)
                    first = c;
                if (k == 0x1f)
                    last = c;
                char* nx = c + 0x100;
                k++;
                *(GP(char)*)c = nx;
                c = nx;
            }
            *(GP(char)*)last = l->freeh;
            l->freeh = first;
        }
    }
    o->a0 = arg;
    o->f4 = lbl_8038A1C4[0];
    o->f8 = lbl_8038A1C8[0];
    o->f1c = lbl_8038A1CC[0];
    o->f20 = lbl_8038A1D0[0];
    o->f24 = lbl_8038A1D4[0];
    o->s28 = 200;
    o->s30 = 0;
    o->fc = lbl_8038A1CC[0];
    o->f10 = 0;
    o->f18 = lbl_8038A1CC[0];
    o->f14 = lbl_8038A1CC[0];
    return o;
}
