#include "port/types.h"
extern "C" {
extern char lbl_803550E0[], lbl_80355100[], lbl_8035511C[], lbl_8035513C[], lbl_80355164[], lbl_80355188[];
extern char lbl_803551B0[], lbl_803551CC[], lbl_803551E4[];
int dblLoad(char*, int, int);
}
struct WorldDef { char pad[0x30]; S32 set; };
extern "C" WorldDef gLevels[];
// Load the world's creature bank set (1 or 2).
extern "C" void fn_80088748(void* o, int world)
{
    switch (gLevels[world].set) {
    case 2:
        dblLoad(lbl_803550E0, 0, 0);
        dblLoad(lbl_80355100, 0, 0);
        dblLoad(lbl_8035511C, 0, 0);
        dblLoad(lbl_8035513C, 0, 0);
        dblLoad(lbl_80355164, 0, 0);
        dblLoad(lbl_80355188, 0, 0);
        break;
    case 1:
        dblLoad(lbl_803551B0, 0, 0);
        dblLoad(lbl_803551CC, 0, 0);
        dblLoad(lbl_803551E4, 0, 0);
        dblLoad(lbl_8035513C, 0, 0);
        dblLoad(lbl_80355164, 0, 0);
        dblLoad(lbl_80355188, 0, 0);
        break;
    case 0:
    default:
        break;
    }
}
