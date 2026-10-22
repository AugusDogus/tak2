#include "port/types.h"
extern "C" int fn_801BFEA8(char*, int, int);
// Check the header block's checksum (0x140 bytes).
extern "C" int fn_80071F20(void* o, S32* sums, char* data)
{
    return sums[0] == fn_801BFEA8(data, 0x140, 0);
}
