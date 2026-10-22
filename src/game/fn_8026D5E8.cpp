#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/rayquery.h"
#include "game/segquery.h"
#define SQF(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8021D378(void* mgr, void* node, void* pool, void* query);   // out a4=38
extern F32 lbl_80382CD4[], lbl_80382CD8[], lbl_80382CDC[], lbl_80382CE0[]; }

// Second cast of an iteration: same as RayQueryCast but the pool limit comes from +0x14 (no pool reset).
static inline char* CastNoReset(RayQuery* rq) {
    char* mgr = lbl_80405750;
    char* pool = mgr + 0x4;
    char* n;
    if (pool) {
        int top = SQF(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= (unsigned)SQF(int, pool, 0x14)) {
            n = 0;
        } else {
            n = SQF(char*, pool, 0x0) + top;
            SQF(int, n, 0x4) = SQF(int, pool, 0x10);
            int t = SQF(int, pool, 0xc);
            SQF(int, pool, 0x10) = t;
            SQF(int, pool, 0xc) = t + 0x18;
            SQF(int, n, 0x8) = t + 0x18;
            SQF(int, n, 0xc) = SQF(int, pool, 0xc);
        }
        if (n) { SQF(int, n, 0x14) = 0; SQF(void*, n, 0x10) = lbl_80344E50; SQF(char*, n, 0x0) = pool; }
    } else {
        n = (char*)fn_801BB8D8(0x18);
        SQF(char*, n, 0x0) = pool;
        SQF(char*, n, 0x14) = pool;
        SQF(void*, n, 0x10) = lbl_80344E50;
    }
    if (!n) return 0;
    fn_8021D378(mgr, n, pool, rq);
    if (SQF(int, n, 0x14) == 0) {
        PoolDelete(n);
        return 0;
    }
    return n;
}

// Mean height above the ground of the polyline points (this+0x1c, count this+0x18) found by casting a downward
// ray from 1.0 above each point (a second cast from the fixed height lbl_80405900 when that one misses); stored at
// this+0x28 and returned. Skipped when the stored value is below the threshold.
extern "C" float fn_8026D5E8(char* t) {
    if (F(float, t, 0x28) > lbl_80382CD4[0]) {
        int misses = 0;
        float zero = lbl_80382CD8[0];
        float sum = zero;
        int n = F(int, t, 0x18);
        float one = lbl_80382CDC[0];
        float dirY = lbl_80382CE0[0];
        F32* pt = 0;
        for (int i = 0; i < n; i++) {
            pt = (F32*)(F(char*, t, 0x1c) + i * 12);
            RayQuery rq;
            RayQueryInit(&rq, Vec3f(pt[0], pt[1] + one, pt[2]), dirY, zero);
            int hit = RayQueryCast(&rq);
            if (!hit) {
                char* R = (char*)&rq + 0x5c;
                SQF(float, R, 0x08) = lbl_80405900;
                SQF(Vec3f, R, 0x10) = Vec3f(zero, dirY, zero);
                hit = CastNoReset(&rq) != 0;
            }
            if (!hit) {
                misses++;
            } else {
                float hy = RayQueryHit(&rq).y;
                if (!(hy >= pt[1])) sum = sum + (pt[1] - hy);
            }
            fn_80004020(&rq, 2);
        }
        float avg;
        if (misses == F(int, t, 0x18)) avg = lbl_80382CD8[0];
        else avg = sum / (float)(F(int, t, 0x18) - misses);
        F(float, t, 0x28) = avg;
    }
    return F(float, t, 0x28);
}
