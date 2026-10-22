#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
extern const char lbl_80383370[];
extern const F32 lbl_80383384[];
int fn_8018E650(char*, const char*, ...);
int fn_80190E70(char*);
}
struct Rec { char pad[0x60]; F32 f60; char pad2[0xc]; U32 fl; char name[0x40]; };
struct PList {
    GP(GP(Rec)) data;
    S32 count, cap, grow, clearOnFree;
    void Insert(int i, Rec* const& v)
    {
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(Rec)* nd = (GP(Rec)*)new char[newSize];
            if (!nd)
                return;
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
        GP(Rec)* d = data;
        GP(Rec)* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
    }
};
struct O { char pad[4]; S32 idx; char pad2[0x10]; PList l; char pad3[0x34 - 0x2c]; S32 num; };
extern "C" void fn_802787E8(O* o, Rec* r)
{
    char buf[0x20];
    Rec* rec = r;
    fn_8018E650(buf, lbl_80383370, o->num);
    memset(rec->name, 0, 0x40);
    memcpy(rec->name, buf, fn_80190E70(buf));
    rec->f60 = lbl_80383384[0];
    rec->fl &= ~1u;
    int i = o->idx;
    if (i < 0 || i > o->l.count)
        i = o->l.count;
    o->l.Insert(i, rec);
    o->l.data[o->idx] = rec;
    o->idx++;
}
