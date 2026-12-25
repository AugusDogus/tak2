// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int GetPathMgr(void);
void *PathManager__FindPath(int, char *, int);
int fn_802E6394(void *, void *, void *);
int WaterPathMesh__BindPath(void *self, void *arg1, char *arg2) {
    int pm; void *path1; void *path2;
    pm = GetPathMgr();
    if (pm == 0) return 0;
    path1 = PathManager__FindPath(pm, arg2 + 24, -1);
    path2 = PathManager__FindPath(pm, arg2 + 56, -1);
    if ((path1 == 0) || (path2 == 0)) return 0;
    return fn_802E6394(arg1, path1, path2);
}
}
