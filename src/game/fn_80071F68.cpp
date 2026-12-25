#include "port/types.h"
extern "C" int Hash__Buffer32(char*, int, int);
// Check the data block's checksum (0x11800 bytes).
extern "C" int fn_80071F68(void* o, S32* sums, char* data)
{
    return sums[1] == Hash__Buffer32(data, 0x11800, 0);
}
