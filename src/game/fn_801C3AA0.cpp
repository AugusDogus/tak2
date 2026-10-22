#include "port/types.h"
// ppcdiff-coverage: the 10 uncovered instructions are RingRef::Get index wraps, dead here (i runs over [0, count))
extern "C" {
void fn_801C1A48(void*, const char*, ...);   // message
void fn_801C1B80(void*, const char*, ...);   // info
void fn_801C1AE4(void*, const char*, ...);   // warning
int fn_80190C20(const char*, const char*);   // compare
extern char lbl_8037A7A4[], lbl_8037A7B0[], lbl_8037A7BC[], lbl_8037A7C8[], lbl_8037A7CC[];
}
struct Ring { GP(S32) data; S32 count; };
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Get(int i) const {
        int n = r->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return r->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; S32 sel; };
// "list" command: the elements, the selected one marked.
extern "C" int fn_801C3AA0(Mgr* o)
{
    fn_801C1A48(o, lbl_8037A7A4);
    for (int i = 0; i < o->ring.r->count; i++) {
        int s = o->sel;
        int e = o->ring.Get(i);
        const char* m = lbl_8037A7BC;
        if (o->ring.Get(i) != s) m = lbl_8037A7C8;
        fn_801C1A48(o, lbl_8037A7B0, e, m);
    }
    fn_801C1A48(o, lbl_8037A7CC);
    return 1;
}
