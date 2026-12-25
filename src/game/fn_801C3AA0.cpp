#include "port/types.h"
extern "C" {
void CmdCon__Print(void*, const char*, ...);   // message
void CmdCon__PrintNotify(void*, const char*, ...);   // info
void CmdCon__PrintError(void*, const char*, ...);   // warning
int strcasecmp(const char*, const char*);   // compare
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
extern "C" int Cmd_contexts(Mgr* o)
{
    CmdCon__Print(o, lbl_8037A7A4);
    for (int i = 0; i < o->ring.Count(); i++)
        CmdCon__Print(o, lbl_8037A7B0, o->ring.Get(i), o->ring.Get(i) == o->sel ? lbl_8037A7BC : lbl_8037A7C8);
    CmdCon__Print(o, lbl_8037A7CC);
    return 1;
}
