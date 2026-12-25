#include "port/types.h"
extern "C" {
char* ts_PopString(void*, void*, S32*);
int ts_PopInt(void*, void*);
int GetPathMgr(void);
int fn_8026C1CC(int, const char*);
int PathManager__FindPath(int, const char*, int);
void ts_PushInt(void*, void*, int);
}

// Script (name1, name2, unused int): PathManager__FindPath lookup of name1 under name2's entry. Both
// strings share one own flag, as in the original.
extern "C" void GetSplinePath(char* a, void* b) {
    int own;
    char* s1 = ts_PopString(a, b, &own);
    char* s2 = ts_PopString(a, b, &own);
    ts_PopInt(a, b);
    int x = GetPathMgr();
    int r = PathManager__FindPath(x, s1, fn_8026C1CC(GetPathMgr(), s2));
    if (own) {
        if (s1) delete[] s1;
        if (s2) delete[] s2;
    }
    ts_PushInt(a, b, r);
}
