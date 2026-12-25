#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
int sprintf(char*, const char*, ...) asm("fn_8018E650");
int fn_80190E70(char*);
}
struct Rec {
    char pad[0x60]; F32 f60; char pad2[0xc]; U32 fl; char name[0x40];
    void SetName(char* s) { memset(name, 0, 0x40); memcpy(name, s, fn_80190E70(s)); }
};
struct PList {
    GP(GP(Rec)) data;
    S32 count, cap, grow, clearOnFree;
    void Insert(int i, Rec* const& v)
    {
        if (i < 0 || i > count)
            i = count;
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
    GP(Rec)& operator[](int i) { return data[i]; }
};
struct O { char pad[4]; S32 idx; char pad2[0x10]; PList l; char pad3[0x34 - 0x2c]; S32 num; };
extern "C" void fn_802787E8(O* o, Rec* rec)
{
    char buf[0x20];
     
    sprintf(buf, "dynamic Light #%ld", o->num);
    rec->SetName(buf);
    rec->f60 = 1.0f;
    rec->fl &= ~1u;
    o->l.Insert(o->idx, rec);
    o->l[o->idx] = rec;
    o->idx++;
}
