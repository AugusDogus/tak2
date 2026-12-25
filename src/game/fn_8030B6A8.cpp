// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xfffe
// ppcdiff-run: --sane PPC_ARGS=a1=0,a2=0xffff PPC_POKE=0x80406118=1,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=3,0x92000008=8,0x92000010=1,0x92100000=0x92200000,0x92100004=0,0x92100008=0x92400000
// ppcdiff-run: --sane PPC_ARGS=a1=0,a2=0xffff PPC_POKE=0x80406118=0,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=3,0x92000008=8,0x92000010=0
#include "port/types.h"
#include "game/alloc.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct Emitter { virtual ~Emitter(); };
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void operator delete(void* p) { PORT_DELETE(p); }
#endif
    Array(int n, int clear) {
        data = (T*)PORT_NEW_ARR(char, n * sizeof(T));
        count = 0;
        cap = n;
        grow = n;
        clearOnFree = clear;
        f14 = 0;
    }
    ~Array() { if (data) PORT_DELETE(data); }
    void Clear() {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
};
typedef Array<GP(Emitter)> List;
struct RingRef {
    GP(List) r;
    S32 owns;
    void Init(int n, int own) { r = new List(n, 0); owns = own; }
    void Free() { delete (List*)r; }
    GP(Emitter)& Get(int i) const {
        List* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
    void Clear() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) delete Get(i);
        }
        r->Clear();
    }
};
extern "C" {
extern RingRef lbl_80406114;       // live emitters
}
// Static initialisation and destruction of the emitter list (priority 0xffff).
extern "C" void fn_8030B6A8(int init, int prio)
{
    if (prio == 0xffff) {
        if (init) lbl_80406114.Init(8, 1);
        else { lbl_80406114.Clear(); lbl_80406114.Free(); }
    }
}
