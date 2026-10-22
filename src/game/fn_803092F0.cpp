// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=2,0x92100008=8,0x9210000c=4,0x92100010=1
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=4,0x92100008=4,0x9210000c=4,0x92100010=1
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=4,0x92100008=4,0x9210000c=4,0x92100010=0
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0,0x92100004=0,0x92100008=0,0x9210000c=4,0x92100010=1
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=4,0x92100008=4,0x9210000c=4,0x92100010=1 PPC_RET=fn_801BB95C=0
// ppcdiff-plain: off the emitter list header is random memory; the runs set it
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
struct V4 { S32 a, b, c, d; };
extern "C" {
extern GP(char) lbl_80406114;               // list of live emitters (data, count, capacity, growth, zero-fill)
void* fn_801BB8D8(int);                  // new
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
int fn_802B7A88(int, int, float);
char* fn_80309718(char* p, Vec3f* a, Vec3f* b, int i80, int i84, int i9c, int i94, V4* c1,
                  float f88, float f8c, float f90, float f60, float f64, float f68, float f98, float ff4,
                  V4* c2, V4* c3, float s1, float s2, int s3, float s4, float s5);
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
// Spawn a particle emitter: a 0x10c-byte emitter is constructed with all the arguments (fn_80309718) and appended
// to the global emitter list (which grows by its step when full; a failed growth leaves the emitter unlisted);
// fn_802B7A88(0, 0, 1) is called and the emitter returned.
extern "C" char* fn_803092F0(Vec3f* a, Vec3f* b, int i80, int i84, int i9c, int i94, V4* c1, V4* c2,
                             float f88, float f8c, float f90, float f60, float f64, float f68, float f98, float ff4,
                             V4* c3, float s1, float s2, int s3, float s4, float s5)
{
    char* e = fn_80309718((char*)fn_801BB8D8(0x10c), a, b, i80, i84, i9c, i94, c1, f88, f8c, f90, f60, f64, f68, f98,
                          ff4, c2, c3, s1, s2, s3, s4, s5);
    char* arr = lbl_80406114;
    S32 idx = F(S32, arr, 4);
    bool add = true;
    if (idx == F(S32, arr, 8)) {
        S32 newBytes = (idx + F(S32, arr, 0xc)) * 4;
        char* nd = (char*)fn_801BB95C(newBytes);
        if (nd == 0) {
            add = false;
        } else {
            if (F(GP(char), arr, 0) != 0) {
                memcpy(nd, F(GP(char), arr, 0), (unsigned)(idx * 4));
                if (F(GP(char), arr, 0) != 0) fn_801BB9E0(F(GP(char), arr, 0));
            }
            S32 zero = F(S32, arr, 0x10);
            F(GP(char), arr, 0) = nd;
            F(S32, arr, 8) = F(S32, arr, 8) + F(S32, arr, 0xc);
            if (zero != 0) memset(nd + idx * 4, 0, (unsigned)(newBytes - idx * 4));
        }
    }
    if (add) {
        char* d = F(GP(char), arr, 0);
        S32 tail = F(S32, arr, 4) - idx;
        if (tail != 0) memmove(d + idx * 4 + 4, d + idx * 4, (unsigned)(tail * 4));
        F(GP(char), d, idx * 4) = e;
        F(S32, arr, 4) = F(S32, arr, 4) + 1;
    }
    fn_802B7A88(0, 0, 1.0f);
    return e;
}
