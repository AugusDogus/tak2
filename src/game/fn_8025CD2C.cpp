#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Arr { GP(GP(char)) data; S32 count; S32 cap; S32 grow; S32 clr; };
struct Obj { char pad[0x64]; VS2(a) VS1(b) virtual void Dtor(int); };
extern "C" {
char* fn_80268D30(void*);
char* fn_80268EC0(void*);
int fn_80190C20(const char*, const char*);
void fn_8025DA3C(void*, void*);
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
static inline char* Get(Arr* a, int i)
{
    int n = a->count;
    int k = i;
    if (i < 0) {
        do k += n; while (k < 0);
    }
    GP(char)* d = a->data;
    if (k >= n) {
        do k -= n; while (k >= n);
    }
    return d[k];
}
// &a[i] with the ring wrap (the original tests the slot address, not the data pointer, before reading the element)
static inline GP(char)* Slot(Arr* a, int i)
{
    int n = a->count;
    int k = i;
    if (i < 0) {
        do k += n; while (k < 0);
    }
    GP(char)* d = a->data;
    if (k >= n) {
        do k -= n; while (k >= n);
    }
    return d + k;
}
static inline void RemoveAt(Arr* r, int i)
{
    int j = i;
    if (i < 0)
        j = r->count - 1;
    else if (!(i < r->count))
        return;
    GP(char)* dd = r->data;
    int rest = r->count - (j + 1);
    if (rest > 0)
        memmove(dd + j, dd + j + 1, rest * 4);
    int c = r->count - 1;
    r->count = c;
    if (r->clr)
        memset(r->data + c, 0, 4);
}
extern "C" int fn_8025CD2C(char* o, const char* key)
{
    int i;
    for (i = 0; i < F(Arr*, o, 0x190)->count; i++) {
        if (fn_80190C20(fn_80268D30(Get(F(Arr*, o, 0x190), i)), key) == 0) {
            Arr* a = F(Arr*, o, 0x190);
            char* e = Get(a, i);
            if (e) {
                F(char*, e, 0) = F(char*, o, 0x1b8);
                F(char*, o, 0x1b8) = e;
            }
            if (F(int, o, 0x194) != 0) {         // the owner flag next to the array pointer (lwz 4(o+0x190)), not the count
                GP(char)* slot = Slot(a, i);
                char* e2 = slot ? *slot : 0;
                if (e2)
                    delete e2;
            }
            RemoveAt(a, i);
            return 1;
        }
    }
    for (i = 0; i < F(Arr*, o, 0x188)->count; i++) {
        if (fn_80190C20(fn_80268EC0(Get(F(Arr*, o, 0x188), i)), key) == 0) {
            Arr* a = F(Arr*, o, 0x188);
            fn_8025DA3C(o, Get(a, i));
            if (F(int, o, 0x18c) != 0) {         // owner flag next to the second array pointer
                char* e = Get(F(Arr*, o, 0x188), i);
                if (e)
                    ((Obj*)e)->Dtor(3);
            }
            RemoveAt(a, i);
            return 1;
        }
    }
    return 0;
}
