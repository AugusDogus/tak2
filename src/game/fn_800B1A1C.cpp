#include "port/types.h"
#include "math/vec.h"
struct Mote {               // one particle: effect handle, position, the point it is tied to, velocity
    S32 fx;
    Vec3f pos, home, vel;
    F32 age;
    F32 leash;
};
struct Swarm;
extern "C" {
extern S32 lbl_80405F88;                 // random seed
void fn_800B1910(char*, int);            // effect callback
Vec3f fn_800B1768(Swarm*, Vec3f);        // random point near a position
float fn_801CDFCC(S32* seed, float lo, float hi);
int fn_8028DAB4(const char* name, Vec3f* pos, Vec3f* vel, F32* age, int, void (*cb)(char*, int), Swarm* owner, float, float);
int fn_802919D8(unsigned h, float f);
float fn_80291A0C(unsigned h);
}
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);   // called unprototyped-style (crclr cr1eq) in the original
void* memmove(void*, const void*, unsigned int);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    T& operator[](int i) { return data[i]; }
    int Insert(int i, const T& v) {
        if (i < 0 || i > count) i = count;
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
        T* at = data + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        *at = v;
        count++;
        return 1;
    }
};
struct Swarm {
    char p0[0x5cc];
    Array<Mote> list;
    S32 max;
    F32 spread;
    Vec3f last, prev;
};
static inline void Normalize(Vec3f& r)
{
    float l = r.Ref().Length();
    r *= 1.0f / l;
}
static inline Vec3f Unit(const Vec3f& v)
{
    Vec3f u = v;
    Normalize(u);
    return u;
}
// Add a particle at index `idx` of the swarm: it starts at the previous position of the swarm and is tied to a
// random point near the current one, random leash 0.2..0.35, velocity = the way to that point limited to the
// leash. Then its effect is spawned (every other one with reversed phase).
// ppcdiff-plain: off an index outside 0..count leaves the original's unset stack element in the array
extern "C" int fn_800B1A1C(Swarm* s, int idx)
{
    Mote m;
    s->list.Insert(idx, m);
    s->list[idx].pos = s->prev;
    s->list[idx].home = fn_800B1768(s, s->last);
    s->list[idx].leash = fn_801CDFCC(&lbl_80405F88, 0.2f, 0.35f);
    Vec3f d = s->list[idx].home - s->list[idx].pos;
    if (d.Length() > s->list[idx].leash) s->list[idx].vel = Unit(d) * s->list[idx].leash;
    else s->list[idx].vel = d;
    s->list[idx].age = 0.0f;
    s->list[idx].fx = fn_8028DAB4("BeeSwarm", &s->list[idx].pos, &s->list[idx].vel, &s->list[idx].age, 0, fn_800B1910, s, 1.0f, 1.0f);
    if ((idx & 1) == 0) {
        float phase = fn_80291A0C(s->list[idx].fx);
        fn_802919D8(s->list[idx].fx, -phase);
    }
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=3,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=3,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=3,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=4 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=4,a1+0x5d4=6,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=4,a1+0x5d4=6,a1+0x5d8=4,a1+0x5dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=3,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=5,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=1,a1+0x5d4=1,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=0,a1+0x5d4=2,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=3,a1+0x5d8=2,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=3,a1+0x5d4=5,a1+0x5d8=4,a1+0x5dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=0,a1+0x5d4=0,a1+0x5d8=4,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x5cc=0x92600000,a1+0x5d0=0,a1+0x5d4=2,a1+0x5d8=4,a1+0x5dc=1
