#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Prov { char pad[0x14]; VS1(a) virtual Vec3f Get1(float); virtual Vec3f Get2(float); };
extern "C" {
extern const char lbl_8037D084[];
extern const char lbl_8037D08C[];
extern const char lbl_8037D094[];
extern const F32 lbl_8037D0B0[];
extern S32 gConsole;
int strcasecmp(const char*, const char*);
void* GetPathMgr(void);
int PathManager__FindPath(void*, const char*, int);
void CmdCon__PrintNotify(int, const char*, ...);
void PathFollower__SetupBoundingMatePaths(void*);
void fn_8026BB30(int, int);
}
#define KEEP 0x7fffffff
extern "C" void fn_801FD230(char* o, const char* name, float f1, float f2, float f3, float f4, float f5,
                            int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    F(int, o, 4) = 0;
    if (!name || !*name)
        return;
    if (!strcasecmp(name, lbl_8037D084))
        return;
    if (strcasecmp(name, lbl_8037D08C)) {
        int r = PathManager__FindPath(GetPathMgr(), name, -1);
        F(int, o, 4) = r;
        if (r != 0)
            goto ok;
        if (i)
            F(int, o, 4) = *(S32*)GetPathMgr();
    }
    if (F(int, o, 4) == 0) {
        CmdCon__PrintNotify(gConsole, lbl_8037D094, name);
        return;
    }
ok:
    float z = lbl_8037D0B0[0];
    if (f1 != z)
        F(float, o, 0x2c) = f1;
    if (f2 != z) {
        F(float, o, 0x28) = f2;
        F(float, o, 0x24) = f2;
    }
    if (f3 != z)
        F(float, o, 0x30) = f3;
    if (f4 != z)
        F(float, o, 0x34) = f4;
    if (f5 != z)
        F(float, o, 0x64) = f5;
    if (a != KEEP) F(int, o, 0x90) = a != 0;
    if (b != KEEP) F(int, o, 0x94) = b != 0;
    if (c != KEEP) F(int, o, 0x80) = c != 0;
    if (d != KEEP) F(int, o, 0x84) = d != 0;
    if (e != KEEP) F(int, o, 0x88) = e != 0;
    if (f != KEEP) F(int, o, 0x98) = f != 0;
    Prov* p = F(Prov*, o, 4);
    F(Vec3f, o, 0x44) = p->Get1(F(float, o, 0x1c));
    F(Vec3f, o, 0x38) = F(Prov*, o, 4)->Get2(F(float, o, 0x1c));
    if (g != KEEP && g != 0)
        PathFollower__SetupBoundingMatePaths(o);
    if (h != KEEP && F(int, o, 4)) {
        if (h != 0)
            fn_8026BB30(F(int, o, 4), 1);
        else
            fn_8026BB30(F(int, o, 4), 0);
    }
}
