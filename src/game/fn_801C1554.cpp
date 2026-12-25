#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/pool.h"
extern "C" {
extern char lbl_8037A2E0[];              // all-hits result vtable
extern char lbl_80344EA0[];              // base vtable
extern U32 lbl_80406FD8;
void Heap_Delete(void*);                 // operator delete
}
struct Ray {
    S32 kind;
    F32 from[3], dir[3];
    U32 flags;                           // +0x1c
    F32 t20, t24, t28;
    S32 owner;                           // +0x2c
    S32 busy;
    // Set the end distance that belongs to the query type.
    void SetRange(float t) {
        switch (flags & lbl_80406FD8) {
        case 0x10: t24 = t; break;
        case 0x20: t20 = t; break;
        case 0x30: t28 = t; break;
        }
    }
};
// All-hits result node dtor: give the ray its range back (when this node set it), free the hit
// array, invalidate the list stamp, then the base part.
extern "C" void fn_801C1554(char* n, int flags)
{
    F(char*, n, 0x10) = lbl_8037A2E0;
    if (F(int, n, 0x34)) {
        Ray* r = (Ray*)F(char*, n, 0x18);
        int owner = F(int, n, 0x7e8);
        float t = F(float, n, 0x7ec);
        if (r->busy && n == F(char*, r, 0x2c)) {
            r->owner = owner;
            r->SetRange(t);
        }
    }
    if (F(char*, n, 0x48)) PoolDelete(F(char*, n, 0x48));
    char* L = n + 0x7d0;
    char* o = F(char*, L, 0);
    if (o && F(int, L, 0xc) && F(int, L, 0xc) == F(int, o, 0x18)) {
        int k = (F(int, L, 0xc) & 0x7fffffff) + 1;
        F(int, o, 0x18) = k;
        if (k < 0) F(int, o, 0x18) = 0;
    }
    F(int, L, 0xc) = 0;
    F(char*, n, 0x10) = lbl_80344EA0;
    if (flags & 1) Heap_Delete(n);
}
