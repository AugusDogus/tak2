#include "port/types.h"
extern "C" {
void fn_801C6074(void*, int);            // element dtor
void memmove(void*, const void*, int);
void memset(void*, int, int);
int fn_80190C20(const char*, const char*);   // compare names
}
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 b;
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Get(int i) const {
        int n = r->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return r->data[i];
    }
    S32* GetP(int i) const {
        int n = r->count;
        S32* d = r->data;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return d + i;
    }
    int Remove(int idx) {
        Ring* q = r;
        if (idx < 0) idx = q->count - 1;
        else if (idx >= q->count) return 0;
        S32* at = q->data + idx;
        int m = q->count - (idx + 1);
        if (m > 0) memmove(at, at + 1, m * 4);
        int c = q->count - 1;
        q->count = c;
        if (q->clear) memset(q->data + c, 0, 4);
        return 1;
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
    GP(char) line;
    S32 lineSize;
};
// Index of the element called name (-1 if there is none).
extern "C" int fn_801C34A4(Mgr* o, const char* name)
{
    for (int i = 0; i < o->ring.r->count; i++)
        if (!fn_80190C20(name, (const char*)o->ring.Get(i))) return i;
    return -1;
}
