#include "port/types.h"
extern "C" {
extern char lbl_803811B0[];
extern char lbl_803811D0[];
void fn_8023DE0C(void*, void*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
extern "C" void* __builtin_new(unsigned);
extern "C" void* __builtin_vec_new(unsigned);
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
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
struct O { GP(char) vt; S32 w4, w8, wc, w10; S32 a14[2]; S32 a1c[2]; char pad[0x24 - 0x24]; char s24[0xc]; char s30[0xc]; S32 w3c, w40, w44, w48; Pool p; };
extern "C" O* fn_802465F0(O* o)
{
    o->vt = lbl_803811B0;
    int zero = 0;
    o->w8 = 0x40;
    o->w4 = zero;
    o->w10 = zero;
    o->wc = zero;
    for (unsigned k = 0; k <= 1; k++) {
        o->a14[k] = zero;
        o->a1c[k] = zero;
    }
    fn_8023DE0C(o->s24, o);
    F(char*, o, 0x2c) = lbl_803811D0;
    fn_8023DE0C(o->s30, o);
    F(char*, o, 0x38) = lbl_803811D0;
    o->w40 = zero;
    o->w3c = zero;
    o->w48 = zero;
    o->w44 = zero;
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
    char* blk = (char*)__builtin_vec_new(0x180);
    if (blk) {
        if (l->l->Add(blk)) {
            char* first = 0;
            char* last = 0;
            char* c = blk;
            int k = 0;
            for (int n = 0x10; n; n--) {
                if (k == 0)
                    first = c;
                if (k == 0xf)
                    last = c;
                char* nx = c + 0x18;
                k++;
                *(GP(char)*)c = nx;
                c = nx;
            }
            *(GP(char)*)last = l->freeh;
            l->freeh = first;
        }
    }
    return o;
}
