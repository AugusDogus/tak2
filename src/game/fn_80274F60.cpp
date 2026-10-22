#include "port/types.h"
extern "C" char* fn_802735E8(int, unsigned short, char*, int, U16*, GP(char)*, S32*, S32*);
// Find the entry of kind named name in group gid (its size to *size when given).
extern "C" char* fn_80274F60(unsigned short kind, char* name, int gid, S32* size)
{
    return fn_802735E8(gid, kind, name, 0, 0, 0, size, 0);
}
