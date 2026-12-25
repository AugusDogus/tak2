// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801C1F04=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=a3+0=0 PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
extern "C" {
extern char lbl_8037A69C[], lbl_8037A6AC[], lbl_8037A6BC[], lbl_8037A6D4[];
void fn_801C1A48(void*, const char*, ...);   // message
void fn_801C1B80(void*, const char*, ...);   // info
void fn_801C1AE4(void*, const char*, ...);   // warning
int fn_801C1F04(void*, const char*);     // select by name
}
struct Ring { GP(GP(char)) data; S32 count; };   // ring of context names
struct RingRef {
    GP(Ring) r;
    S32 owns;
    GP(char)& Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        if (n <= i) {
            do i -= n; while (i >= n);
        }
        return q->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; GP(char) sel; };
// "select" command: without a name report whether the default element is selected; otherwise
// select the named one (info or warning).
extern "C" int fn_801C3700(Mgr* o, const char* cmd, const char* name)
{
    if (!name[0]) {
        if (o->sel == o->ring.Get(0)) fn_801C1A48(o, lbl_8037A69C);   // "Global context."
        else fn_801C1A48(o, lbl_8037A6AC, (char*)o->sel);   // "Context '%s'.": the original passes sel (r5, loaded for the compare)
        return 1;
    }
    int r = fn_801C1F04(o, name);
    if (r) fn_801C1B80(o, lbl_8037A6BC, name);
    else fn_801C1AE4(o, lbl_8037A6D4, name);
    return r;
}
