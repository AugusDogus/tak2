// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x264=1,a1+0x450=0x40000000 PPC_VRET=0x92000000 PPC_RETFSEQ=fn_801E1E30=4.0/2.0
// ppcdiff-run: --sane PPC_POKE=a1+0x264=1,0x92000014=0x42c80000,0x92000008=0 PPC_VRET=0x92000000 PPC_RETFSEQ=fn_801E1E30=4.0/0.0
// ppcdiff-run: --sane PPC_POKE=a1+0x264=1,0x92000014=0x41200000,0x92000008=0 PPC_VRET=0x92000000 PPC_RETFSEQ=fn_801E1E30=1e30/1e-30
// ppcdiff-run: --sane PPC_POKE=a1+0x264=0,a1+0x450=0x40000000 PPC_VRET=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x264=1 PPC_VRET=0x92000000 PPC_RETFSEQ=fn_801E1E30=4.0/2.0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x264=1 PPC_VRET=0x92000000 PPC_RETFSEQ=fn_801E1E30=4.0/2.0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801E1DFC(void*);                                     // ini: back to the root section
void fn_801E1E00(void*, const char*);                        // ini: select section
float fn_801E1E30(char*, const char*, const char*);          // ini: float value
extern char lbl_803D55F4[];                                  // settings/ini reader
extern const char lbl_8035B298[];                            // "voltrigger_info"
extern const char lbl_8035B30C[];                            // "maxupdraft"
extern const char lbl_8035B318[];                            // "falloff"
extern const float lbl_8035B320[];                           // 1
extern const float lbl_8035B324[];                           // 3.39e38
extern const float lbl_8035B328[];                           // 20
}
struct Bounder { VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual char* Box(); };
// Division x / y would be zero / overflow: exponent fields of the addressable parameters
static inline int Over(float x, float y) { U32 ex = (*(unsigned*)&x >> 23) & 0xff; if (ex != 0) return ((*(unsigned*)&y >> 23) & 0xff) >= ex + 0x7f; return 1; }
// Updraft trigger setup: the box height (max y - min y of the bounder at +0x190); when +0x264 is set the
// voltrigger_info tuning gives the maximum updraft (+0x450) and the falloff (default 1); +0x454 is updraft /
// falloff (FLT_MAX when that would divide by zero or overflow). A box lower than 20 records the shortfall at +0x444.
extern "C" void fn_800ACB24(char* o)
{
    Bounder* b = (Bounder*)(o + 0x190);
    float top = F(F32, b->Box(), 0x14);
    float height = top - F(F32, b->Box(), 8);
    float falloff = lbl_8035B320[0];
    if (F(S32, o, 0x264) != 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8035B298);
        F(F32, o, 0x450) = fn_801E1E30(lbl_803D55F4, lbl_8035B30C, lbl_8035B30C);
        falloff = fn_801E1E30(lbl_803D55F4, lbl_8035B318, lbl_8035B318);
    }
    if (Over(falloff, F(F32, o, 0x450))) F(F32, o, 0x454) = lbl_8035B324[0];
    else F(F32, o, 0x454) = F(F32, o, 0x450) / falloff;
    if (!(height >= lbl_8035B328[0])) F(F32, o, 0x444) = height - lbl_8035B328[0];
}
