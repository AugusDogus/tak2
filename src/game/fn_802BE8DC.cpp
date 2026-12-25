#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct GDLObj { GP(U8) start; U32 length; GP(U8) ptr; GP(U8) top; };
struct VtxDesc { S32 attr, type; };
struct VtxDescList;
extern "C" void fn_802C1438(VtxDescList*);  // out a1=55
struct VtxDescList {
    VtxDesc e[27];
    S32 n;                               // +0xd8
    VtxDescList() { fn_802C1438(this); }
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
extern GP(GDLObj) lbl_80406308;          // current display list
extern GP(Sys) lbl_804058E4;
void* fn_801BA0CC(int, int);
void fn_8019DD60(void*);
void fn_8019DE3C(void*);
void fn_80324848(GDLObj*, void*, U32);          // GDInitGDLObj
void fn_803249B4(void (*)(void));               // GDSetOverflowCallback
void fn_803249BC(VtxDescList*);  // in a1=55       GDSetVtxDescv
void fn_80324984(void);                         // GDOverflowed
void fn_8032488C(void);                         // GDPadCurr32
void fn_80324860(void);                         // GDFlushCurrToMem
void fn_802BE8D4(void);
}
static inline void GDOverflowCheck(unsigned size)
{
    if (lbl_80406308->ptr + size > lbl_80406308->top) fn_80324984();
}
static inline void GDPut(unsigned char v) { *lbl_80406308->ptr++ = v; }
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
    o->list = fn_801BA0CC(size, 0x20);
    fn_8019DD60(lbl_804058E4->lock);
    PORT_TEMP0(GDLObj, dl);
    fn_80324848(&dl, o->list, size);
    lbl_80406308 = &dl;
    fn_803249B4(fn_802BE8D4);
    desc.Add(9, 3);
    if (v->flags & 2) desc.Add(0xa, 3);
    if (v->flags & 1) desc.Add(0xb, 3);
    desc.Add(0xd, 3);
    fn_803249BC(&desc);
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
    fn_8032488C();
    fn_80324860();
    o->listSize = lbl_80406308->ptr - lbl_80406308->start;
    fn_8019DE3C(lbl_804058E4->lock);
}
