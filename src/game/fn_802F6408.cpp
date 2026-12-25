#include "port/types.h"
extern "C" { extern char lbl_8038B198[]; extern char lbl_8038B4E0[]; extern char lbl_80384500[]; void ProcModel__Destroy(void* p, int a); void SwooshStreak__DestroyResource(void* p, int a); void SceneMgr__DetachInstance(void* p, int a); int MemFree(void* p); }
struct O { GP(char) vt; char pad[0x3c]; GP(void) p40; GP(void) p44; };
extern "C" void LevelObjectList__DestroyEntry(O* o, int a) {
    o->vt = lbl_8038B198;
    ProcModel__Destroy((char*)o + 0x4c, 2);
    SwooshStreak__DestroyResource((char*)o + 0x48, 2);
    o->vt = lbl_8038B4E0;
    SceneMgr__DetachInstance(o->p40, 0);
    MemFree(o->p40);
    MemFree(o->p44);
    o->vt = lbl_80384500;
    if (a & 1) delete o;
}
