#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_80407054, lbl_80407058;
int fn_8024EE5C(void*, void*, int, S32*);  // in a4=1 out a4=1
}
static inline Vec3f* NodePos(char* o, int i) { return (Vec3f*)(F(char*, o, 0xc) + i * 0x34 + 0x28); }
static inline bool Skip(char* o, int i)
{
    int fl = F(int, F(char*, o, 0x3c) + i * 0x6c, 4);
    bool r = false;
    if (!(fl & lbl_80407058)) {
        if (fl & lbl_80407054)
            r = true;
    }
    return r;
}
static inline float Dist2(char* o, const Vec3f& p, int i)
{
    Vec3f d = p - *NodePos(o, i);
    Vec3f e = d;
    return (e * e).Ref().Sum();
}
extern "C" int fn_8024E848(char* o, Vec3f* p, int start, int count)
{
    int n = F(int, o, 8);
    float d0 = Dist2(o, *p, 0);
    float lim = (float)n * F(float, o, 0x14);
    lim = lim * lim;
    if (d0 > lim)
        return -1;
    int cur = start;
    int local = cur;
    float best = lim;
    if (cur < 0) {
        if (!Skip(o, 0)) {
            best = d0;
            cur = 0;
        }
        for (int i = 1; i < F(int, o, 8); i++) {
            if (Skip(o, i))
                continue;
            float d = Dist2(o, *p, i);
            if (d < best) {
                best = d;
                cur = i;
            }
        }
        if (cur < 0)
            return -1;
        local = cur;
        if (!fn_8024EE5C(o, p, cur, &local))
            return -1;
    } else if (Skip(o, cur)) {
        int lo = cur - 1;
        int hi = cur + 1;
        while (lo >= 0 && Skip(o, lo))
            lo--;
        int nn = F(int, o, 8);
        while (hi < nn && Skip(o, hi))
            hi++;
        if (lo < 0) {
            if (hi >= nn)
                return -1;
            cur = hi;
        } else if (hi >= nn) {
            cur = lo;
        } else if (cur - lo > hi - cur) {
            cur = hi;
        } else {
            cur = lo;
        }
    }
    for (int k = 0; k < count; k++) {
        float d = Dist2(o, *p, cur);
        int c0 = cur;
        int i = cur - 1;
        while (i >= 0 && !Skip(o, i)) {
            float e = Dist2(o, *p, i);
            if (e > d)
                break;
            cur = i;
            d = e;
            i = cur - 1;
        }
        i = c0 + 1;
        while (i < F(int, o, 8) && !Skip(o, i)) {
            float e = Dist2(o, *p, i);
            if (e > d)
                break;
            cur = i;
            d = e;
            i = cur + 1;
        }
        if (!fn_8024EE5C(o, p, cur, &local))
            return -1;
    }
    return cur;
}
