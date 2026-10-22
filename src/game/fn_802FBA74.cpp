#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802FD370=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
extern S32 lbl_804060DC;
extern S32 lbl_80405948;
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
char* fn_802FCAD8(char*);
int fn_802FD370(char*, int, int);
void fn_802FCC64(char*, int);
void fn_80190DEC(char*, const char*);   // a string (was int: a truncated pointer on the host; 2026-10-07)
int fn_802FC454(int, int);
char* fn_802DCA4C(int, int);
}
extern "C" void* __builtin_new(unsigned);
struct PList {
    GP(GP(char)) data;
    S32 count, cap, grow, clearOnFree;
    int Insert(int i, char* const& v) {
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
        return 1;
    }
};
struct Owner { GP(PList) list; };
extern "C" char* fn_802FBA74(Owner* ow, int a, int b)
{
    char* o = fn_802FCAD8((char*)__builtin_new(0x2d0));
    if (fn_802FD370(o, a, b)) {
        PList* l = ow->list;
        char* t = o;
        if (l->Insert(l->count, t)) {
            fn_80190DEC((char*)*(S32*)(o + 0x2cc), (const char*)b);
            int id = fn_802FC454(lbl_804060DC, b);
            char* p = fn_802DCA4C(lbl_80405948, b);
            if (p)
                *(S32*)(p + 0x40) = id;
            *(S32*)(o + 8) = id;
            return o;
        }
    }
    if (o)
        fn_802FCC64(o, 3);
    return 0;
}
