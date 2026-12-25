// ppcdiff-run: PPC_POKE=a1+0x7c=0
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00030000,a1+0x6c=0x00030000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00030000,a1+0x6c=0x00010000,a1+0x68=4,0x92100414=6,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00010000,a1+0x6c=0x00030000,a1+0x68=1,0x92100414=3,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00050000,a1+0x6c=0x00010000,a1+0x68=1,0x92100414=3,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0xffff0000,a1+0x6c=0x00010000,a1+0x68=0,0x92100414=2,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00020000,a1+0x6c=0x00010000,a1+0x68=9,0x92100414=0,0x92100448=0x92200000
#include "port/types.h"
#include "math/vec.h"
extern "C" U32 lbl_80407060;           // "hidden" flag bit of a path segment
struct Seg { S32 f0; U32 flags; char p8[0x4c]; F32 invLen; char p58[0x14]; };   // 0x6c bytes
struct Path {
    char p0[8]; S32 n; char pc[0x30]; GP(Seg) segs;
    int Count() { return n; } U32 Flags(int i) { if (i >= 0 && i < n) return segs[i].flags; return 0; }
    void SetFlags(int i, U32 f) { if (i >= 0 && i < n) segs[i].flags = f; }
    void SetLength(int i, float len) { if (i >= 0 && i < n && !IsZero(len, 1.0f)) segs[i].invLen = 1.0f / len; }
};
struct Vehicle { char p0[0x40c]; Path path; };
struct Follower { char p0[0x64]; S16 seg; S32 cur; S16 last; char p6e[0xe]; GP(Vehicle) veh; };
// Shows the first segments (up to s+0x64) of the path of the driven vehicle (s+0x7c) and hides the rest, when the
// segment changed since last time (s+0x6c): segments 1..seg-1 lose the hidden bit and get unit length; the others get
// the bit, the segment s+0x68 among them stretched to 20.
extern "C" void fn_801435F0(Follower* s)
{
    if (!s->veh) return;
    if (s->seg == s->last) return;
    s->last = s->seg;
    for (int i = 1; i < s->seg; i++) {
        U32 f = s->veh->path.Flags(i);
        f &= ~lbl_80407060;
        s->veh->path.SetFlags(i, f);
        s->veh->path.SetLength(i, 1.0f);
    }
    for (int i = s->seg; i < s->veh->path.Count(); i++) {
        U32 f = s->veh->path.Flags(i);
        f |= lbl_80407060;
        s->veh->path.SetFlags(i, f);
        if (i == s->cur)
            s->veh->path.SetLength(i, 20.0f);
        else
            s->veh->path.SetLength(i, 1.0f);
    }
}
