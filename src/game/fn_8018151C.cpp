#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned long);
void Heap_Delete(void*);                 // delete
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
        if (r->data != 0) Heap_Delete((void*)r->data);
        Heap_Delete(r);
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
    if (flags & 1) Heap_Delete(o);
}
