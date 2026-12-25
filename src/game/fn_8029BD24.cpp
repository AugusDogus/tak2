#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern U32 lbl_803D6A9C[]; }
extern "C" int SceneMgr__IsBucketEnabled(int v)
{
    switch (lbl_803D6A9C[0]) {
    case 0:
    default: return 1;
    case 1: return v == 1;
    case 2: return v == 3;
    case 3: return v == 0;
    case 4: return v == 4;
    case 5: return v == 2;
    }
}
