#include "port/types.h"
#include "game/vtab.h"
extern "C" int WaterMesh__ClampTextureCount(int u, int x)
{
    if (x > 0) {
        if (x <= 2) return 1;
        int r = 2;
        if (x <= 5) return r;
    }
    return 0;
}
