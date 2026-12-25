extern "C" {
extern int gGfxContext;
void* fn_8027342C(int);
int fn_80274C38(void*, int);
void* fn_8027345C(void);
void fn_802739F8(int);
void TevMaterialCache__Clear(int);
}
extern "C" void DBFileMgr__UnloadAll(int a)
{
    for (void* p = fn_8027342C(12); p; p = fn_8027345C()) fn_80274C38(p, a);
    fn_802739F8(0x20);
    TevMaterialCache__Clear(gGfxContext);
}
