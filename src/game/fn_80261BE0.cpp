#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct Sub { S32 a, b, c, d; Sub() { b = 0; a = 0; c = 1; d = 0; } };
struct Tmp { S32 a; S32 b; };
struct Big { char d[0x64]; };
struct Obj { char pad[0x50]; GP(char) vt; Sub sub; char pad2[4]; };
struct Src { char pad[4]; U32 size; char pad2[0x58]; char data[1]; };
struct Owner { char pad[0x64]; GP(void) p64; char pad2[8]; S32 off; };
extern "C" {
extern char lbl_80382710[];
void DCStoreRange(void*, int);
void DCInvalidateRange(void*, int);
void ARStartDMA(int, void*, int, int);
int ARGetDMAStatus(void);
void SoundDriver__InitSampleFormat(void*, void*);
int fn_80262BFC(void*, void*, void*, int, void*);
}
extern "C" Obj* fn_80261BE0(Owner* o, int unused, Src* s)
{
    char* d = s->data;
    unsigned len = (s->size + 1) >> 1;
    len = (len + 0x1f) & ~0x1f;
    DCStoreRange(d, len);
    DCInvalidateRange(d, len);
    int dst = o->off;
    o->off = dst + len;
    ARStartDMA(0, d, dst, len);
    Tmp tmp;
    tmp.a = 7;
    tmp.b = 0x5622;
    SoundDriver__InitSampleFormat(&tmp, s);
    Obj* obj = (Obj*)new Big;
    fn_80262BFC(obj, o->p64, s, dst, &tmp);
    obj->vt = lbl_80382710;
    new (&obj->sub) Sub;
    while (ARGetDMAStatus()) {}
    return obj;
}
