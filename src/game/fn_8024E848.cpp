#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
extern "C" S32 lbl_80407058, lbl_80407054;
// One link of the chain: scene node, local rotation, position.
struct Link { S32 node; Mtx33 rot; Vec3f pos; };
struct State { S32 f0; S32 flags; char p8[0x6c - 8]; };
struct Chain;
extern "C" int fn_8024EE5C(Chain*, Vec3f*, int, S32*);  // in a4=1 out a4=1
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    S32 view;             // 0x10
    F32 length;           // 0x14, length of one link
    char p18[0x3c - 0x18];
    GP(State) states;     // 0x3c
    int Pinned(int i) const {
        int r = 0;
        if (!(states[i].flags & lbl_80407058) && (states[i].flags & lbl_80407054)) r = 1;
        return r;
    }
};
// Finds the link of the chain nearest to point p and bends the chain onto it. start is the link to search from, or
// negative for a search of all links; pinned links are skipped. Returns the link, or -1 if p is out of reach.
extern "C" int fn_8024E848(Chain* o, Vec3f* p, int start, int steps)
{
    float best = o->count * o->length;
    best *= best;
    Vec3f d = *p - o->links[0].pos;
    float dist = LenSq(d);
    int i;
    if (dist > best) return -1;
    int cur = start;
    S32 low = cur;
    if (cur < 0) {
        if (!o->Pinned(0)) {
            best = dist;
            cur = 0;
        }
        for (i = 1; i < o->count; i++) {
            if (!o->Pinned(i)) {
                d = *p - o->links[i].pos;
                dist = (d * d).Ref().Sum();
                if (!(dist >= best)) {
                    best = dist;
                    cur = i;
                }
            }
        }
        if (cur < 0) return -1;
        low = cur;
        if (!fn_8024EE5C(o, p, cur, &low)) return -1;
    } else if (o->Pinned(cur)) {
        int lo = start - 1;
        while (lo >= 0 && o->Pinned(lo)) lo--;
        int hi = start + 1;
        while (hi < o->count && o->Pinned(hi)) hi++;
        if (lo < 0) {
            if (hi >= o->count) return -1;
            cur = hi;
        } else if (hi < o->count) {
            int down = start - lo;
            int up = hi - start;
            cur = hi;
            if (down <= up) cur = lo;
        } else {
            cur = lo;
        }
    }
    for (i = 0; i < steps; i++) {
        d = *p - o->links[cur].pos;
        best = (d * d).Ref().Sum();
        int from = cur;
        int j = cur - 1;
        while (j >= 0 && !o->Pinned(j)) {
            d = *p - o->links[j].pos;
            dist = (d * d).Ref().Sum();
            if (dist > best) break;
            cur = j;
            best = dist;
            j = cur - 1;
        }
        j = from + 1;
        while (j < o->count && !o->Pinned(j)) {
            d = *p - o->links[j].pos;
            dist = (d * d).Ref().Sum();
            if (dist > best) break;
            cur = j;
            best = dist;
            j = cur + 1;
        }
        if (!fn_8024EE5C(o, p, cur, &low)) return -1;
    }
    return cur;
}
