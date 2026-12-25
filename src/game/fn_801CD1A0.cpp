#include "port/types.h"
// True when any of the object's four pending-work words is set.
extern "C" int PartitionMgr__IsBusy(char* o)
{
    int r = 0;
    if (PORT_F(S32, o, 0x15c) || PORT_F(S32, o, 0x158) || PORT_F(S32, o, 0x134) || PORT_F(S32, o, 0x144)) r = 1;
    return r;
}
