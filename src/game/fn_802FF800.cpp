#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
#endif
extern "C" {
int fn_8030518C(void*, float);
void fn_803042D4(void*, int);
}
struct Mat { char pad[0x48]; F32 t; };
inline void Destroy(Mat* x) { if (x) fn_803042D4(x, 3); }
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
    void RemoveAt(int i)
    {
        if (i >= 0) {
            if (i < count) goto ok;
            return;
        }
        i = count - 1;
    ok:
        GP(T)* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * 4);
        count--;
        if (clearOnFree)
            memset(data + count, 0, 4);
    }
};
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    GP(T)* Slot(int i)
    {
        Ring<T>* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data + i;
    }
    void Delete(int i)
    {
        if (owns) {
            GP(T)* p = Slot(i);
            if (p) Destroy((T*)*p);
        }
        r->RemoveAt(i);
    }
};
struct Host { char pad[0x10]; RingRef<Mat> mats; };
extern "C" void fn_802FF800(Host* h, float dt)
{
    for (int i = h->mats.r->count - 1; i >= 0; i--) {
        Mat* e = h->mats.r->At(i);
        fn_8030518C(e, dt);
        if (e->t > 0.0f) {
            e->t -= dt;
            if (e->t <= 0.0f) h->mats.Delete(i);
        }
    }
}
