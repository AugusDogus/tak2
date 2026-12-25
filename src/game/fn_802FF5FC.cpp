#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
#endif
struct Wave { char pad[0x28]; virtual ~Wave(); virtual int S1(float, float, float); };
template <class T> inline void Destroy(T* x) { if (x) delete x; }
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
struct Host { char pad[0xe0]; RingRef<Wave> waves; F32 f8, fc; };
extern "C" void fn_802FF5FC(Host* h, float dt)
{
    float a = h->f8 * dt;
    float b = h->fc * dt;
    for (int i = h->waves.r->count - 1; i >= 0; i--) {
        Wave* e = h->waves.r->At(i);
        if (e->S1(dt, a, b)) {
            h->waves.r->At(i);
            h->waves.Delete(i);
        }
    }
}
