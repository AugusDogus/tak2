// ppcdiff-run: PPC_SEEDSTUB=1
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
void fn_8029F9D8(int);                   // destroy sprite
void fn_801BAC74(void*);                 // free
void* fn_801BA0CC(int, int);             // aligned alloc
U32* fn_801BCFFC(int);                   // section colour
int fn_8029F2E4(int, int, int, int, Vec3f*, void*, U32*, int);   // create sprite  // in a5=12
float fn_801BD02C(int);                  // section load
int fn_8029F760(int, S32*, GP(Vec3f)*, S32*, S32*);   // sprite buffers  // out a3=1
}
// ppcdiff-run: PPC_RET=fn_801BCFE4=2,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x3f000000/0x3b000000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=1,0x803D6FCC=0x92100000,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-run: PPC_RET=fn_801BCFE4=2,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x40000000/0x3e800000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=2,0x803D6FCC=0x92100000,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-run: PPC_RET=fn_801BCFE4=3,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x3c000000/0x3f800000/0xbf800000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=0,0x803D6FCC=0x0,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-run: PPC_RET=fn_801BCFE4=0,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x3f000000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=2,0x803D6FCC=0x92100000,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-plain: off random player/layer counts never finish (step limit) and the sprite query returns no quad; steered runs set both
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
            for (i = 0; i < lbl_803D6F84.nBars; i++) fn_8029F9D8(lbl_803D6F84.bars[i]);
            fn_801BAC74(lbl_803D6F84.bars);
        }
        lbl_803D6F84.nBars = n;
        lbl_803D6F84.bars = (S32*)fn_801BA0CC(n * sizeof(S32), 8);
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
            U32 c = *fn_801BCFFC(i);
            lbl_803D6F84.bars[i] = fn_8029F2E4(0x12345678, 0, 0x8000, 0x20, v, 0, &c, -1);
        }
    }
    for (i = 0; i < n; i++) {
        float s = fn_801BD02C(i);
        if (!(s >= 0.005f)) s = 0.005f;
        if (!(s <= 1.0f)) s = 1.0f;
        GP(Vec3f) q;
        fn_8029F760(lbl_803D6F84.bars[i], 0, &q, 0, 0);
        float right = s * 0.8f + 0.13f;
        q[1].x = right;
        q[2].x = right;
    }
}
