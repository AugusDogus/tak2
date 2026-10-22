#include "port/types.h"
extern "C" {
extern const F32 lbl_8038A574[];
void fn_802F6E98(void*, int);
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
struct O { S32 a; S32 cap; GP(PList) l; S32 p0c; S32 p10, p14; S32 p18; GP(PList) l2; S32 f20; F32 f24; S32 f28; };
extern "C" O* fn_802F6A88(O* o)
{
    int zero = 0;
    o->a = zero;
    o->p0c = zero;
    o->cap = 0x10;
    PList* p = (PList*)__builtin_new(0x18);
    int eight = 8;
    p->data = (GP(char)*)__builtin_vec_new(0x20);
    int four = 4;
    o->l = p;
    p->cap = eight;
    p->grow = four;
    p->f14 = zero;
    p->count = zero;
    p->clearOnFree = zero;
    char* blk = (char*)__builtin_vec_new(0x10800);
    if (blk) {
        if (o->l->Add(blk)) {
            char* first = 0;
            char* last = 0;
            char* c = blk;
            int k = 0;
            for (int n = 256; n; n--) {
                if (k == 0)
                    first = c;
                if (k == 255)
                    last = c;
                char* nx = c + 0x108;
                k++;
                *(GP(char)*)c = nx;
                c = nx;
            }
            *(GP(char)*)last = (char*)o->a;
            o->a = (int)first;
        }
    }
    PList* q = (PList*)__builtin_new(0x18);
    int z2 = 0;
    q->data = (GP(char)*)__builtin_vec_new(4);
    int one = 1;
    q->grow = 8;
    o->l2 = q;
    q->count = z2;
    q->cap = one;
    q->clearOnFree = z2;
    q->f14 = z2;
    o->f20 = one;
    o->p18 = z2;
    o->f28 = one;
    o->p10 = z2;
    o->p14 = z2;
    fn_802F6E98(o, 0x3e8);
    o->f24 = lbl_8038A574[0];
    return o;
}
