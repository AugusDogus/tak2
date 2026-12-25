#include "port/types.h"
extern "C" {
void* Heap_NewArray(int);
int EffectHandle__Release(void*);
void Heap_DeleteArray(void*);
void fn_802D21F8(void*);
void* memcpy(void*, const void*, ...);
}
struct O { char pad[0x168]; GP(GP(void)) data; S32 count; };
extern "C" int fn_802D5AF4(O* o, int n)
{
    if (o->count == n) return 1;
    GP(void)* nd = (GP(void)*)new char[n * 4];
    if (!nd) return 0;
    int cnt = o->count;
    if (cnt < n) {
        if (o->data) memcpy(nd, o->data, cnt * 4);
        for (int i = o->count; i < n; i++) nd[i] = 0;
    } else {
        if (o->data) memcpy(nd, o->data, n * 4);
        for (int i = n; i < o->count; i++) {
            if (o->data[i]) EffectHandle__Release(o->data[i]);
        }
    }
    if (o->data) delete[] o->data;
    o->data = nd;
    o->count = n;
    fn_802D21F8(o);
    return 1;
}
