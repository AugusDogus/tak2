// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000000=0x92100000,0x92000004=1,0x92100004=3,0x92100000=0x92200000,0x92200004=0,0x92100010=1,0x92100008=4,0x9200000c=0x92300000,0x92000010=1,0x92300004=2,0x92300000=0x92400000,0x92400000=0,0x92300010=1,0x92300008=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x92000000=0x92100000,0x92000004=0,0x92100004=3,0x92100000=0,0x92100010=1,0x9200000c=0x92300000,0x92000010=0,0x92300004=2,0x92300000=0x92400000,0x92300010=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x92000000=0,0x92000004=0,0x9200000c=0,0x92000010=0
// ppcdiff-plain: off the ring counts are random; the runs build both rings
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned long);
void fn_801BB9E0(void*);                 // delete
void fn_802FCC64(char*, int);            // patch destructor
void fn_8030670C(void* self, int flags); // source destructor
}
struct Ring { GP(GP(char)) data; S32 count; S32 cap; S32 pad; S32 clear; char*& operator[](S32 idx) { S32 cnt = count; while (idx < 0) idx += cnt; while (idx >= cnt) idx -= cnt; return data[idx]; } };
static inline void Clear(Ring* r)
{
    if (r->clear != 0 && r->data != 0) memset((void*)r->data, 0, (U32)r->cap << 2);
    r->count = 0;
}
static inline void Free(Ring* r)
{
    if (r != 0) {
        if (r->data != 0) fn_801BB9E0((void*)r->data);
        fn_801BB9E0(r);
    }
}
// Destructor of the terrain set (o): destroys every source of the ring +0xc (when owned, +0x10) and every patch
// of the ring +0 (when owned, +4), empties and frees both rings. Bit 0 of flags frees the object.
extern "C" void fn_8018151C(char* o, int flags)
{
    char* b = o + 0xc;
    if (F(S32, b, 4) != 0) {
        U32 n = (U32)F(GP(Ring), o, 0xc)->count;
        for (U32 i = 0; i < n; i++) {
            char* e = (*F(GP(Ring), b, 0))[(S32)i];
            if (e != 0) fn_8030670C(e, 3);
        }
    }
    Clear(F(GP(Ring), b, 0));
    Free(F(GP(Ring), b, 0));
    if (F(S32, o, 4) != 0) {
        U32 n = (U32)F(GP(Ring), o, 0)->count;
        for (U32 i = 0; i < n; i++) {
            char* e = (*F(GP(Ring), o, 0))[(S32)i];
            if (e != 0) fn_802FCC64(e, 3);
        }
    }
    Clear(F(GP(Ring), o, 0));
    Free(F(GP(Ring), o, 0));
    if (flags & 1) fn_801BB9E0(o);
}
