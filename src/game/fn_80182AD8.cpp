#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned);
void fn_80086274(char*, int);                 // member destructor
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

struct Arr {
    GP(GP(char)) data; S32 count; S32 cap; S32 step; S32 clear;
    GP(char)& operator[](int i) { return data[i]; }
    char* At(int i) {
        int c = count;
        while (i < 0) i += c;
        while (i >= c) i -= c;
        return (*this)[i];
    }
};

// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920003dc=1,0x920003d8=0x92100000,0x92100000=0x92200000,0x92100004=3,0x92100008=4,0x92100010=1,0x92200000=0x92300000,0x92300030=0x92400000,0x92200004=0x92300100,0x92300130=0x92400000,0x92200008=0x92300200,0x92300230=0x92400000,0x92400038=0,0x9240003c=0x93000038
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x920003dc=1,0x920003d8=0x92100000,0x92100000=0x92200000,0x92100004=3,0x92100008=4,0x92100010=0,0x92200000=0x92300000,0x92300030=0x92400000,0x92200004=0x0,0x92200008=0x92300200,0x92300230=0x92400000,0x92400038=0,0x9240003c=0x93000038
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920003dc=0,0x920003d8=0x92100000,0x92100000=0x92200000,0x92100004=2,0x92100008=4,0x92100010=1,0x92200000=0x92300000,0x92300030=0x92400000,0x92200004=0x92300100,0x92300130=0x92400000,0x92400038=0,0x9240003c=0x93000038
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x920003dc=1,0x920003d8=0x92100000,0x92100000=0x92200000,0x92100004=0,0x92100008=4,0x92100010=1,0x92400038=0,0x9240003c=0x93000038
// ppcdiff-plain: off random memory gives huge element counts (step limit); every steered run builds the array
// Destructor: when the object owns its elements (+0x3dc) delete each (virtual dtor at vptr +0x30, entry 0x38) through the
// ring-wrapped index of the array at +0x3d8 (+0 data, +4 count, +8 capacity, +0x10 clear-on-free), free the array,
// destroy the +0x50 member and free the object on flag 1.
extern "C" void fn_80182AD8(char* o, int flags) {
    char* h = o + 0x3d8;
    if (F(S32, h, 4)) {
        unsigned n = F(S32, F(GP(char), o, 0x3d8), 4);
        for (unsigned i = 0; i < n; i++) {
            char* e = F(GP(Arr), h, 0)->At(i);
            if (e) VFN(void, (char*, int), e, 0x30, 0x38)(VTHIS(e, 0x30, 0x38), 3);
        }
    }
    char* a = F(GP(char), h, 0);
    if (F(S32, a, 0x10) && F(GP(char), a, 0)) memset(F(GP(char), a, 0), 0, F(S32, a, 8) * 4);
    F(S32, a, 4) = 0;
    a = F(GP(char), h, 0);
    if (a) {
        if (F(GP(char), a, 0)) delete F(GP(char), a, 0);
        delete a;
    }
    fn_80086274(o + 0x50, 2);
    if (flags & 1) delete o;
}
