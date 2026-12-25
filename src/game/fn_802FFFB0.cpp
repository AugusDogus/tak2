#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memcpy(void*, const void*, unsigned int);
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
}
#endif
extern "C" {
void* Heap_NewArray(unsigned int);
void Heap_Delete(void*);
void fn_803042D4(void*, int);
void fn_80305134(void*, void*);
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
    void Insert(int at, GP(T) const& v)
    {
        if (count == cap) {
            unsigned oldSize = count * sizeof(GP(T));
            unsigned newSize = (count + grow) * sizeof(GP(T));
            GP(T)* p = (GP(T)*)Heap_NewArray(newSize);
            if (p == 0) return;
            if (data) {
                memcpy(p, data, oldSize);
                if (data) Heap_Delete(data);
            }
            data = p;
            cap = cap + grow;
            if (clearOnFree) memset((char*)p + oldSize, 0, newSize - oldSize);
        }
        GP(T)* d = data;
        GP(T)* slot = d + at;
        int tail = count - at;
        if (tail) memmove(slot + 1, slot, tail * sizeof(GP(T)));
        d[at] = v;
        count++;
    }
    void Add(GP(T) const& v) { Insert(count, v); }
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
    void Add(T* v) { Ring<T>* q = r; GP(T) p = v; q->Add(p); }
};
struct Host { char pad[0x10]; RingRef<Mat> mats; };
// Adds a decal; at most ten, the one with the least time left makes room.
extern "C" void fn_802FFFB0(Host* h, Mat* m)
{
    int n = h->mats.r->count;
    if (n == 10) {
        float least = m->t;
        Mat* old = m;
        int at;
        for (int i = 0; i < n; i++) {
            Mat* e = h->mats.r->At(i);
            if (e->t < least) {
                least = e->t;
                old = e;
                at = i;
            }
        }
        if (old != m) {
            h->mats.Delete(at);
        } else {
            Destroy(m);
            return;
        }
    }
    h->mats.Add(m);
    fn_80305134(m, h);
}
