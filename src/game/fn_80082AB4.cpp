// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801CB364=0x92600000 PPC_POKE=0x92600000=0x92610000,0x92600004=0x92620000
// ppcdiff-run: PPC_RET=fn_801CB364=0x92600000 PPC_POKE=0x92600000=0,0x92600004=0x92620000,0x92620000=0x92630000
// ppcdiff-run: PPC_RET=fn_801CB364=0
// ppcdiff-run: PPC_RETSEQ=fn_801BB95C=0x92700000/0 PPC_RET=fn_801CB364=0
#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#include <new>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
#ifndef TAK2_HOST
inline void* operator new(unsigned, void* p) { return p; }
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
// Free-list pool: blocks of n nodes; the first word of a free node points to the next one.
template <class T> struct Pool {
    GP(T) head;
    S32 n;
    GP(Array<GP(T)>) blocks;
    S32 used;
    Pool(int perBlock, int initial)
    {
        n = perBlock;
        head = 0;
        used = 0;
        Init(initial);
    }
    void Init(int c)
    {
        if (n == 0) blocks = new Array<GP(T)>(1, 0);
        else blocks = new Array<GP(T)>(8, 4);
        Grow(c);
    }
    int Grow(int c)
    {
        GP(T) blk = PORT_NEW_ARR(T, c);
        if (!blk) return 0;
        if (!blocks->Add(blk)) return 0;
        T* first;
        T* last;
        T* p = blk;
        for (unsigned i = 0; i < (unsigned)c; i++) {
            if (i == 0) first = p;
            if ((int)i == c - 1) last = p;
            T* nx = p + 1;
            p->next = nx;
            p = nx;
        }
        last->next = head;
        head = first;
        return 1;
    }
    T* Alloc()
    {
        if (!blocks) Init(n);
        if (!head) {
            if (n) {
                if (!Grow(n)) return 0;
            } else {
                return 0;
            }
        }
        T* p = head;
        head = p->next;
        return p;
    }
};
struct Node { GP(Node) next; char pad[0x1c8 - 4]; };
struct List { S32 head, tail, pad, count; List() { tail = 0; head = 0; pad = 0; count = 0; } };
struct Handle {
    GP(char) p;
    GP(GP(char)) pp;
    char* Get() { return p ? p : *pp; }
};
struct Sound { char pad[8]; F32 volume; };
struct Mgr { char pad[0x18]; GP(char) vt; List list; Pool<Node> pool; S32 sound; S32 ready; };
extern "C" {
extern char lbl_80368778[], lbl_803D5340[], lbl_803D53E4[];
extern GP(char) lbl_80405788;
extern Handle lbl_80404F80;
extern GP(char) lbl_80404F90;
extern GP(char) lbl_80404F94;
void fn_801CA3F4(Mgr*);
void fn_801CA53C(char*, Mgr*, int);
Handle* fn_801CB364(char*, const char*, int, int);
int fn_8025C378(char*, const char*, int, int);
int fn_8025D1F4(char*, const char*, const char*);
Sound* fn_802640DC(int);
}
// Constructor of the napalm-blob manager: empty list, a pool of 16-node blocks, message registration, the blob model and
// the "Napalm" sound bank.
extern "C" Mgr* fn_80082AB4(Mgr* o)
{
    fn_801CA3F4(o);
    o->vt = lbl_80368778;
    new (&o->list) List;
    new (&o->pool) Pool<Node>(16, 16);
    fn_801CA53C(lbl_803D5340, o, 0xa0000);
    o->ready = 0;
    Handle* h = fn_801CB364(lbl_803D53E4, "replace\\napalmblob.dbl", 0, 0);
    if (h) {
        lbl_80404F80 = *h;
        char* base = lbl_80404F80.Get();
        lbl_80404F90 = base + 0x14;
        lbl_80404F94 = base + 4;
        o->ready = 1;
    }
    fn_8025C378(lbl_80405788, "Napalm", 8, 3);
    o->sound = fn_8025D1F4(lbl_80405788, "napalm", "Napalm");
    fn_802640DC(o->sound)->volume = 20.0f;
    return o;
}
