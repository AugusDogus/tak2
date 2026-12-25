#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
#endif
struct Emitter { virtual ~Emitter(); };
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
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern RingRef<Emitter> lbl_80406114;    // live emitters
extern S32 lbl_8040611C;                 // emitter system is up
int fn_80309CCC(Emitter*, float, void*); // update one emitter; 0 when it has ended
}
// Updates every live emitter (newest first) with the frame time; one that reports its end is destroyed (when the
// list owns its entries) and removed from the list.
extern "C" void fn_80309520(void* ctx)
{
    if (!lbl_8040611C) return;
    float dt = lbl_803D5278[0];
    for (int i = lbl_80406114.r->count - 1; i >= 0; i--) {
        if (!fn_80309CCC(lbl_80406114.r->At(i), dt, ctx)) lbl_80406114.Delete(i);
    }
}
