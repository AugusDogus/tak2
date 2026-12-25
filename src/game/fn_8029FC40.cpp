#include "port/types.h"
#include "math/vec.h"
struct Batch {
    char pad[0x48];
    GP(S32) bars;                        // +0x48 one bar sprite per profile section
    S32 nBars;                           // +0x4c
};
extern "C" {
extern Batch lbl_803D6F84;
int fn_801BCFE4(void);                   // section count
int EffectHandle__Release(int);                   // destroy sprite
int MemFree(void*);                 // free
void* MemAlloc(int, int);             // aligned alloc
U32* Profiler__GetSectionColor(int);                   // section colour
int fn_8029F2E4(int, int, int, int, Vec3f*, void*, U32*, int);   // create sprite  // in a5=12
float fn_801BD02C(int);                  // section load
int EffectHandle__GetInfo(int, S32*, GP(Vec3f)*, S32*, S32*);   // sprite buffers  // out a3=1
}
// Profile bars: one sprite per section, rebuilt when the count changes; the right edge follows the
// section's load clamped to [0.005, 1].
static inline void SetX(Vec3f& v, float x) { v.x = x; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
extern "C" void fn_8029FC40(void)
{
    Vec3f v[4];
    int i;
    int n = fn_801BCFE4();
    if (n != lbl_803D6F84.nBars) {
        if (lbl_803D6F84.bars) {
            for (i = 0; i < lbl_803D6F84.nBars; i++) EffectHandle__Release(lbl_803D6F84.bars[i]);
            MemFree(lbl_803D6F84.bars);
        }
        lbl_803D6F84.nBars = n;
        lbl_803D6F84.bars = (S32*)MemAlloc(n * sizeof(S32), 8);
        SetX(v[0], 0.13f);
        SetX(v[3], 0.13f);
        SetX(v[1], 0.14f);
        SetX(v[2], 0.14f);
        SetZ(v[0], 0.0f);
        SetZ(v[1], 0.0f);
        SetZ(v[2], 0.0f);
        SetZ(v[3], 0.0f);
        float y = 0.04f;
        for (i = 0; i < n; i++) {
            SetY(v[0], y);
            SetY(v[1], y);
            SetY(v[2], y + 0.005f);
            SetY(v[3], y + 0.005f);
            y += 0.005f * 2.5f;
            U32 c = *Profiler__GetSectionColor(i);
            lbl_803D6F84.bars[i] = fn_8029F2E4(0x12345678, 0, 0x8000, 0x20, v, 0, &c, -1);
        }
    }
    for (i = 0; i < n; i++) {
        float s = fn_801BD02C(i);
        if (!(s >= 0.005f)) s = 0.005f;
        if (!(s <= 1.0f)) s = 1.0f;
        GP(Vec3f) q;
        EffectHandle__GetInfo(lbl_803D6F84.bars[i], 0, &q, 0, 0);
        float right = s * 0.8f + 0.13f;
        q[1].x = right;
        q[2].x = right;
    }
}
