// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=0x92000010=0x92100000,0x92100000=0x92200000,0x92100004=10,0x92100008=10,0x9210000c=4,0x92100010=0,0x92100014=0,0x92200000=0x92300000,0x92300048=0x40a00000,0x92200004=0x92300100,0x92300148=0x40400000,0x92200008=0x92300200,0x92300248=0x40e00000,0x9220000c=0x92300300,0x92300348=0x3fc00000,0x92200010=0x92300400,0x92300448=0x41100000,0x92200014=0x92300500,0x92300548=0x40000000,0x92200018=0x92300600,0x92300648=0x41000000,0x9220001c=0x92300700,0x92300748=0x40c00000,0x92200020=0x92300800,0x92300848=0x40800000,0x92200024=0x92300900,0x92300948=0x3f000000,0x92400048=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=0x92000010=0x92100000,0x92100000=0x92200000,0x92100004=10,0x92100008=10,0x9210000c=4,0x92100010=0,0x92100014=0,0x92200000=0x92300000,0x92300048=0x40a00000,0x92200004=0x92300100,0x92300148=0x40400000,0x92200008=0x92300200,0x92300248=0x40e00000,0x9220000c=0x92300300,0x92300348=0x3fc00000,0x92200010=0x92300400,0x92300448=0x41100000,0x92200014=0x92300500,0x92300548=0x40000000,0x92200018=0x92300600,0x92300648=0x41000000,0x9220001c=0x92300700,0x92300748=0x40c00000,0x92200020=0x92300800,0x92300848=0x40800000,0x92200024=0x92300900,0x92300948=0x3f000000,0x92400048=0x3e800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=0x92000010=0x92100000,0x92100000=0x92200000,0x92100004=3,0x92100008=10,0x9210000c=4,0x92100010=1,0x92100014=0,0x92200000=0x92300000,0x92300048=0x40a00000,0x92200004=0x92300100,0x92300148=0x40400000,0x92200008=0x92300200,0x92300248=0x40e00000,0x9220000c=0x92300300,0x92300348=0x3fc00000,0x92200010=0x92300400,0x92300448=0x41100000,0x92200014=0x92300500,0x92300548=0x40000000,0x92200018=0x92300600,0x92300648=0x41000000,0x9220001c=0x92300700,0x92300748=0x40c00000,0x92200020=0x92300800,0x92300848=0x40800000,0x92200024=0x92300900,0x92300948=0x3f000000,0x92400048=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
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
void* fn_801BB95C(unsigned int);
void fn_801BB9E0(void*);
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
            GP(T)* p = (GP(T)*)fn_801BB95C(newSize);
            if (p == 0) return;
            if (data) {
                memcpy(p, data, oldSize);
                if (data) fn_801BB9E0(data);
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
