#include "port/types.h"
extern "C" int Hash__Buffer32(char*, int, int);
// Check the header block's checksum (0x140 bytes).
extern "C" int SaveGame__VerifySmallBlockHash(void* o, S32* sums, char* data)
{
    return sums[0] == Hash__Buffer32(data, 0x140, 0);
}
