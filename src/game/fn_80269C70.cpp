#include "port/types.h"
extern "C" {
extern char lbl_803820F8[];
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
void fn_80268D3C(void*, int, int, int, int);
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
struct O { char pad[0x64]; GP(char) vt; Pool p; };
extern "C" O* fn_80269C70(O* o, int pa4, int pa5, int pa6, int pa7)
{
    Pool* l = &o->p;
    int eight = 8;
    fn_80268D3C(o, pa4, pa5, pa6, pa7);
    int zero = 0;
    o->vt = lbl_803820F8;
    l->n = eight;
    l->freeh = (char*)zero;
    l->z = zero;
    PList* p;
    if (l->n == 0) {
        p = (PList*)__builtin_new(0x18);
        p->data = (GP(char)*)__builtin_vec_new(4);
        p->cap = 1;
        p->f14 = zero;
        p->count = zero;
        p->grow = zero;
    } else {
        p = (PList*)__builtin_new(0x18);
        int four = 4;
        p->data = (GP(char)*)__builtin_vec_new(0x20);
        p->cap = eight;
        p->grow = four;
        p->f14 = zero;
        p->count = zero;
    }
    p->clearOnFree = zero;
    l->l = p;
    char* blk = (char*)__builtin_vec_new(0x5a0);
    if (blk) {
        if (l->l->Add(blk)) {
            char* first = 0;
            char* last = 0;
            char* c = blk;
            int k = 0;
            for (int n = 8; n; n--) {
                if (k == 0)
                    first = c;
                if (k == 7)
                    last = c;
                char* nx = c + 0xb4;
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
