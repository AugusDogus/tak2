#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct Emitter { virtual ~Emitter(); };
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    void Clear() {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
    void Free() {
        if (data) PORT_DELETE(data);
        count = 0;
        cap = 0;
        data = 0;
    }
};
typedef Array<GP(Emitter)> List;
struct RingRef {
    GP(List) r;
    S32 owns;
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
extern S32 lbl_8040611C;           // emitter system is up
}
// Shuts the emitter system down: destroys the live emitters and frees the list.
extern "C" void fn_803091D4(void) {
    if (lbl_8040611C) {
        lbl_8040611C = 0;
        lbl_80406114.Clear();
        lbl_80406114.r->Free();
    }
}
