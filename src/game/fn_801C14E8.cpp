#include "port/types.h"
inline void* operator new(unsigned, void* p) { return p; }
struct Hit {
    S32 obj;
    S32 pad;
    S32 s[8];
    char rest[0x10];
    void Clear() { for (int i = 0; i < 8; i++) s[i] = 0; }
};
struct Hits {
    Hit h[32];
    S32 count;
    Hits()
    {
        int i = 31;
        do {
            S32 none = 0;
            Hit* p = h;
        next:
            p->obj = none;
            p->Clear();
            p++;
            i--;
            if (i != -1) goto next;
        } while (0);
        count = 0;
    }
};
struct List {
    S32 head;
    S32 pad[2];
    S32 a, b, c;
    List() { head = 0; a = 0; b = 0; c = 0; }
};
struct HitResult {
    char head[0x70];
    Hits hits;                           // +0x70
    List list;                           // +0x774
};
// In-place ctor of the all-hits result data (+0x70: 32 hits of 0x38 bytes and a count, +0x774 list).
extern "C" char* fn_801C14E8(char* o)
{
    new (o) HitResult;
    return o;
}
