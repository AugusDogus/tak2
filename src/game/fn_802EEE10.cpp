#include "port/types.h"
#include "game/vtab.h"
extern "C" void SceneMgr__DetachInstance(char* p, int a);
extern "C" void LeafSystem__DetachInstances(int u, char* e, int n)
{
    if (n > 0) {
        char* p = e;
        int cnt = n;
        do {
            SceneMgr__DetachInstance(p, 0);
            p += 0x1c0;
        } while (--cnt);
    }
}
