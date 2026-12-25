// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=2,0x92100008=8,0x9210000c=4,0x92100010=1
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=4,0x92100008=4,0x9210000c=4,0x92100010=1
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=4,0x92100008=4,0x9210000c=4,0x92100010=0
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0,0x92100004=0,0x92100008=0,0x9210000c=4,0x92100010=1
// ppcdiff-run: --sane PPC_POKE=0x80406114=0x92100000,0x92100000=0x92200000,0x92100004=4,0x92100008=4,0x9210000c=4,0x92100010=1 PPC_RET=fn_801BB95C=0
// ppcdiff-plain: off the emitter list header is random memory; the runs set it
#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    T& operator[](int i) { return data[i]; }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};
struct Ctl;
struct Emitter {
    char p[0x10c];
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Emitter(Vec3f* pos, Vec3f* vel, int n80, int n84, float f88, float f8c, float f90, float f60, float f64,
            float f68, float f98, int n9c, float ff4, Ctl* ctl, Vec4f* c0, Vec4f* c1, Vec4f* c2, float s1, float s2,
            int s3, float s4, float s5) asm("fn_80309718");
};
extern "C" {
extern GP(Array<GP(Emitter)>) lbl_80406114;   // live emitters
void fn_802B7A88(float, int, int);
}
static inline void Register(Emitter* e)
{
    GP(Emitter) p = e;
    lbl_80406114->Add(p);
}
// Spawns a particle emitter and appends it to the list of live emitters.
extern "C" Emitter* fn_803092F0(Vec3f* pos, Vec3f* vel, int n80, int n84, float f88, float f8c, float f90, float f60,
                                float f64, float f68, float f98, int n9c, float ff4, Ctl* ctl, Vec4f* c0, Vec4f* c1,
                                Vec4f* c2, float s1, float s2, int s3, float s4, float s5)
{
    Emitter* e = new Emitter(pos, vel, n80, n84, f88, f8c, f90, f60, f64, f68, f98, n9c, ff4, ctl, c0, c1, c2, s1,
                                s2, s3, s4, s5);
    Register(e);
    fn_802B7A88(1.0f, 0, 0);
    return e;
}
