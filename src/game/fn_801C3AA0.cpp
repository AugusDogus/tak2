#include "port/types.h"
// ppcdiff-coverage: the 10 uncovered instructions are RingRef::Get index wraps, dead here (i runs over [0, count))
extern "C" {
void fn_801C1A48(void*, const char*, ...);   // message
void fn_801C1B80(void*, const char*, ...);   // info
void fn_801C1AE4(void*, const char*, ...);   // warning
int fn_80190C20(const char*, const char*);   // compare
extern char lbl_8037A7A4[], lbl_8037A7B0[], lbl_8037A7BC[], lbl_8037A7C8[], lbl_8037A7CC[];
}
struct Ring {
    GP(S32) data;
    S32 count;
    int Count() const { return count; }
    int Wrap(int i) const {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return i;
    }
    S32& At(int i) { i = Wrap(i); return data[i]; }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Count() const { return r->Count(); }
    S32& Get(int i) const { return r->At(i); }
};
struct Mgr { S32 cur; S32 on; RingRef ring; S32 sel; };
// "list" command: the elements, the selected one marked.
extern "C" int fn_801C3AA0(Mgr* o)
{
    fn_801C1A48(o, lbl_8037A7A4);
    for (int i = 0; i < o->ring.Count(); i++)
        fn_801C1A48(o, lbl_8037A7B0, o->ring.Get(i), o->ring.Get(i) == o->sel ? lbl_8037A7BC : lbl_8037A7C8);
    fn_801C1A48(o, lbl_8037A7CC);
    return 1;
}
