// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x264=1 PPC_VRET=0x92000000 PPC_RETF=fn_801E1E30=1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x264=1,0x92000014=0x42c80000,0x92000008=0 PPC_VRET=0x92000000 PPC_RETF=fn_801E1E30=2.0
// ppcdiff-run: --sane PPC_POKE=a1+0x264=1,0x92000014=0x41200000,0x92000008=0 PPC_VRET=0x92000000 PPC_RETF=fn_801E1E30=2.0
// ppcdiff-run: --sane PPC_POKE=a1+0x264=0 PPC_VRET=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x264=1 PPC_VRET=0x92000000 PPC_RETF=fn_801E1E30=0.5
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x264=1 PPC_VRET=0x92000000 PPC_RETF=fn_801E1E30=0.5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_801E1DFC(void*);                                     // ini: back to the root section
void fn_801E1E00(void*, const char*);                        // ini: select section
float fn_801E1E30(char*, const char*, const char*);          // ini: float value
extern char lbl_803D55F4[];                                  // settings/ini reader
extern const char lbl_8035B298[];                            // "voltrigger_info"
extern const char lbl_8035B34C[];                            // "triggerdelay"
extern const char lbl_8035B35C[];                            // "maxrisespeed"
extern const char lbl_8035B36C[];                            // "acceleration"
extern const char lbl_8035B37C[];                            // "activetime"
extern const float lbl_8035B388[];                           // 0
extern const float lbl_8035B38C[];                           // 21
}
struct Bounder { VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual char* Box(); };
// Volume trigger setup: the box height (max y - min y of the bounder at +0x190); when +0x264 is set, the
// voltrigger_info tuning (trigger delay +0x458, max rise speed +0x460, acceleration +0x464, active time +0x468) is
// read, the rise distance (+0x46c) is twice +0x398, the rest position (+0x470) remembered and the trigger sunk by
// that distance; a box lower than 21 records the shortfall at +0x444.
extern "C" void fn_800ACE6C(char* o)
{
    Bounder* b = (Bounder*)(o + 0x190);
    float top = F(F32, b->Box(), 0x14);
    float height = top - F(F32, b->Box(), 8);
    if (F(S32, o, 0x264) != 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8035B298);
        F(F32, o, 0x458) = fn_801E1E30(lbl_803D55F4, lbl_8035B34C, lbl_8035B34C);
        F(F32, o, 0x460) = fn_801E1E30(lbl_803D55F4, lbl_8035B35C, lbl_8035B35C);
        F(F32, o, 0x464) = fn_801E1E30(lbl_803D55F4, lbl_8035B36C, lbl_8035B36C);
        F(F32, o, 0x468) = fn_801E1E30(lbl_803D55F4, lbl_8035B37C, lbl_8035B37C);
        Vec3f* pos = &F(Vec3f, o, 0x34);
        float rise = F(F32, o, 0x398) + F(F32, o, 0x398);
        F(F32, o, 0x46c) = rise;
        F(F32, o, 0x470) = pos->y;
        F(S32, o, 0x478) = 0;
        F(F32, o, 0x45c) = F(F32, o, 0x474) = lbl_8035B388[0];
        pos->y -= rise;
        if (!(height >= lbl_8035B38C[0])) F(F32, o, 0x444) = height - lbl_8035B38C[0];
    }
}
