#include "port/types.h"
extern "C" int fn_801BFEA8(char*, int, int);
// Check the data block's checksum (0x11800 bytes).
extern "C" int fn_80071F68(void* o, S32* sums, char* data)
{
    return sums[1] == fn_801BFEA8(data, 0x11800, 0);
}
