// ppcdiff-run: PPC_RET=fn_802FD370=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g)
    {
        data = PORT_NEW_ARR(T, c);
        cap = c;
        count = 0;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};
struct Obj { char pad[8]; S32 id; char pad2[0x2cc - 0xc]; GP(char) name; };
struct Rec { char pad[0x40]; S32 id; };
struct Owner { GP(Array<GP(Obj)>) list; };
extern "C" {
extern S32 lbl_804060DC;
extern S32 lbl_80405948;
Obj* fn_802FCAD8(void*);
int fn_802FD370(Obj*, int, const char*);
int fn_802FD238(Obj*, int, const char*);
int fn_80190E70(const char*);
void fn_802FCC64(Obj*, int);
void fn_80190DEC(char*, const char*);
int fn_802FC454(int, const char*);
Rec* fn_802DCA4C(int, const char*);
}
static inline int Append(Owner* ow, Obj* o) { return ow->list->Add(o); }
extern "C" Obj* fn_802FBA74(Owner* ow, int a, const char* b)
{
    Obj* o = fn_802FCAD8(operator new(0x2d0));
    if (!fn_802FD370(o, a, b)) {
        if (o) fn_802FCC64(o, 3);
        return 0;
    }
    if (!Append(ow, o)) {
        if (o) fn_802FCC64(o, 3);
        return 0;
    }
    fn_80190DEC(o->name, b);
    int id = fn_802FC454(lbl_804060DC, b);
    Rec* p = fn_802DCA4C(lbl_80405948, b);
    if (p) p->id = id;
    o->id = id;
    return o;
}
