#include "port/types.h"
struct GDLObj { GP(U8) start; U32 length; GP(U8) ptr; GP(U8) top; };
struct VtxDesc { S32 attr, type; };
struct VtxDescList;
extern "C" void VertexDescList__Clear(VtxDescList*);  // out a1=55
struct VtxDescList {
    VtxDesc e[27];
    S32 n;                               // +0xd8
    VtxDescList() { VertexDescList__Clear(this); }
    void Add(int attr, int type)
    {
        if (n < 26) {
            e[n].attr = attr;
            e[n].type = type;
            n++;
        }
    }
};
struct Prim { S32 first, count; };
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    T& operator[](int i) { return data[i]; }
};
struct Strips {
    Array<Prim> prims;                   // +0x00
    Array<U16> idx;                      // +0x18
    char pad30[0x50];
    GP(void) list;                       // +0x80
    S32 listSize;                        // +0x84
};
struct Verts { U32 flags; };             // 1 colour, 2 normal
struct Sys { char pad[0x5c]; char lock[4]; };
extern "C" {
extern GP(GDLObj) __GDCurrentDL;          // current display list
extern GP(Sys) gGfxContext;
void* MemAlloc(int, int);
void OSLockMutex(void*);
void OSUnlockMutex(void*);
void GDInitGDLObj(GDLObj*, void*, U32);          // GDInitGDLObj
void GDSetOverflowCallback(void (*)(void));               // GDSetOverflowCallback
void GDSetVtxDescv(VtxDescList*);  // in a1=55       GDSetVtxDescv
void GDOverflowed(void);                         // GDOverflowed
void GDPadCurr32(void);                         // GDPadCurr32
void GDFlushCurrToMem(void);                         // GDFlushCurrToMem
void fn_802BE8D4(void);
}
static inline void GDOverflowCheck(unsigned size)
{
    if (__GDCurrentDL->ptr + size > __GDCurrentDL->top) GDOverflowed();
}
static inline void GDPut(unsigned char v) { *__GDCurrentDL->ptr++ = v; }
static inline void GDWrite_u8(unsigned char v) { GDOverflowCheck(1); GDPut(v); }
static inline void GDWrite_u16(unsigned short v) { GDOverflowCheck(2); GDPut((unsigned char)(v >> 8)); GDPut((unsigned char)(v & 0xff)); }
static inline void GDBegin(int type, int fmt, unsigned short n) { GDWrite_u8((unsigned char)(type | fmt)); GDWrite_u16(n); }
static inline void GDPosition1x16(unsigned short i) { GDWrite_u16(i); }
static inline void GDNormal1x16(unsigned short i) { GDWrite_u16(i); }
static inline void GDColor1x16(unsigned short i) { GDWrite_u16(i); }
static inline void GDTexCoord1x16(unsigned short i) { GDWrite_u16(i); }
extern "C" void fn_802BE8DC(Strips* o, Verts* v, int mode)
{
    int size = 0;
    int n = o->prims.count;
    Prim* p = o->prims.data;
    for (int i = 0; i < n; i++) {
        size += 3;
        int per = (v->flags & 2) ? 2 : 1;
        if (v->flags & 1) per++;
        per++;
        int bytes = p->count * 2;
        size += per * bytes;
        p++;
    }
    PORT_TEMP0(VtxDescList, desc);
    size = (size + 0x7f) & ~0x1f;
    o->list = MemAlloc(size, 0x20);
    OSLockMutex(gGfxContext->lock);
    PORT_TEMP0(GDLObj, dl);
    GDInitGDLObj(&dl, o->list, size);
    __GDCurrentDL = &dl;
    GDSetOverflowCallback(fn_802BE8D4);
    desc.Add(9, 3);
    if (v->flags & 2) desc.Add(0xa, 3);
    if (v->flags & 1) desc.Add(0xb, 3);
    desc.Add(0xd, 3);
    GDSetVtxDescv(&desc);
    p = o->prims.data;
    for (int i = 0; i < o->prims.count; i++) {
        GDBegin((mode & 1) ? 0xa0 : 0x98, 0, p->count);
        for (U32 j = 0; j < p->count; j++) {
            unsigned short k = o->idx[p->first + j];
            GDPosition1x16(k);
            if (v->flags & 2) GDNormal1x16(k);
            if (v->flags & 1) GDColor1x16(k);
            GDTexCoord1x16(k);
        }
        p++;
    }
    GDPadCurr32();
    GDFlushCurrToMem();
    o->listSize = __GDCurrentDL->ptr - __GDCurrentDL->start;
    OSUnlockMutex(gGfxContext->lock);
}
