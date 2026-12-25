#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" {
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
void fn_802EA61C(void*, int);            // destructor of the member at +0xc
}
struct Emitter {
    char pad[0xc];
    ~Emitter() { fn_802EA61C(pad + 0xc, 2); }
};
struct Ripple {
    F32 in;                              // +0x00 fade-in time
    F32 hold;                            // +0x04 hold time
    F32 out;                             // +0x08 fade-out time
    char pad0c[8];
    F32 t;                               // +0x14 time in the current phase
    F32 alpha;                           // +0x18
    char pad1c[0x14];
    GP(Emitter) fx;                      // +0x30
    char pad34[4];
    S32 persistent;                      // +0x38
    ~Ripple() { delete fx; }
    // Advance by dt (fade in, hold, fade out); 0 when it has faded out.
    int Update(float dt)
    {
        t += dt;
        if (persistent) return 1;
        if (!(t <= in) && !(in <= 0.0f)) {
            t = t - in;
            in = 0.0f;
        } else if (in == 0.0f && !(t <= hold) && !(hold <= 0.0f)) {
            t = t - hold;
            hold = 0.0f;
        }
        if (!(in <= 0.0f)) {
            alpha = 1.0f - (in - t) / in;
        } else if (!(hold <= 0.0f)) {
            alpha = 1.0f;
        } else {
            alpha = (out - t) / out;
            if (t > out) return 0;
        }
        return 1;
    }
};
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
        if (tail > 0) memmove(p, p + 1, tail * sizeof(data[0]));
        count--;
        if (clearOnFree) memset(data + count, 0, sizeof(data[0]));
    }
};
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    int Count() const { return r->count; }
    GP(T)& At(int k) const { return r->At(k); }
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
struct Clock { char pad[0xc]; U32 ms; char pad10[0xc]; F32 dt; char pad20[0x1c]; S32 running; };
extern "C" {
extern S32 lbl_804060F8;                 // surface exists
extern S32 lbl_80406108;                 // use the real-time clock
extern Clock lbl_803D525C;
extern RingRef<Ripple> lbl_803E748C[], lbl_803E7494[], lbl_803E749C[], lbl_803E74A4[];
}
// Age the ripples of the four lists and remove the finished ones.
extern "C" void fn_802F9D98()
{
    if (!lbl_804060F8) return;
    float dt = 0.0f;
    if (lbl_803D525C.running) {
        if (lbl_80406108) dt = (float)lbl_803D525C.ms * 0.001f;
        else dt = lbl_803D525C.dt;
    }
    int i;
    for (i = lbl_803E748C->Count() - 1; i >= 0; i--)
        if (!lbl_803E748C->At(i)->Update(dt)) lbl_803E748C->Delete(i);
    for (i = lbl_803E7494->Count() - 1; i >= 0; i--)
        if (!lbl_803E7494->At(i)->Update(dt)) lbl_803E7494->Delete(i);
    for (i = lbl_803E749C->Count() - 1; i >= 0; i--)
        if (!lbl_803E749C->At(i)->Update(dt)) lbl_803E749C->Delete(i);
    for (i = lbl_803E74A4->Count() - 1; i >= 0; i--)
        if (!lbl_803E74A4->At(i)->Update(dt)) lbl_803E74A4->Delete(i);
}
