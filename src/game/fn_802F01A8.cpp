#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x1c]; S32 v1c; GP(char) p20; S32 v24; };
extern "C" void LeafSystem__AttachInstances(void* a, char* b, int c);
extern "C" void LeafSystem__ShowCluster(void* a, O* o)
{
    if (o->v1c == 0) {
        LeafSystem__AttachInstances(a, o->p20, o->v24);
        o->v1c = 1;
    }
}
