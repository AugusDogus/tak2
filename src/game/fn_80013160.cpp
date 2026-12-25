#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void*, void*);
char* ts_PopString(void*, void*, S32*);
int GetPathMgr(void);
int fn_8026C1CC(int, const char*);
int PathManager__FindNearestPath(int, Vec3f*, int);
void ts_PushInt(void*, void*, int);
}

// Script (x, y, z, name): PathManager__FindNearestPath at (x, y, z) for the entry called name.
extern "C" void GetNearestPath(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    int own;
    char* name = ts_PopString(a, b, &own);
    Vec3f p(x, y, z);
    int x0 = GetPathMgr();
    ts_PushInt(a, b, PathManager__FindNearestPath(x0, &p, fn_8026C1CC(GetPathMgr(), name)));
    if (own && name) delete[] name;
}
