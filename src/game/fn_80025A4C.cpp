#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=0
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct Game { char pad[0x3fc]; F32 fadeA; F32 pad400; F32 fadeB; void SetScale(float s) { fadeB = s; fadeA = s; } };
extern "C" {
extern GP(Game) lbl_80404F64;
int fn_802AB650(void*, void*);
}
// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one.
struct Fade {
    char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps;
    void SetMode(int m, int n = 0)
    {
        switch (mode) {
        case 0: level = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        }
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; level = 0.0f; break;
        case 1: { mode = 1; int k = steps = n; for (int i = 0; i < k; i++) level = level * 0.5f; break; }
        case 2: { mode = 2; int k = steps = n; for (int i = 0; i < k; i++) level = level * 2.0f; break; }
        }
    }
};
extern "C" Fade lbl_803D525C;

// Script (level): slow motion. Levels 1..4 halve the time step 4..1 times (scale 1/16..1/2);
// anything else restores normal speed.
extern "C" void fn_80025A4C(char* a, void* b)
{
    int n = fn_802AB650(a, b);
    if (lbl_803D525C.mode == 0) return;
    switch (n) {
    case 1:
        lbl_803D525C.SetMode(1, 4);
        lbl_80404F64->SetScale(0.0625f);
        break;
    case 2:
        lbl_803D525C.SetMode(1, 3);
        lbl_80404F64->SetScale(0.125f);
        break;
    case 3:
        lbl_803D525C.SetMode(1, 2);
        lbl_80404F64->SetScale(0.25f);
        break;
    case 4:
        lbl_803D525C.SetMode(1, 1);
        lbl_80404F64->SetScale(0.5f);
        break;
    default:
        lbl_803D525C.SetMode(3);
        lbl_80404F64->SetScale(1.0f);
        break;
    }
}
