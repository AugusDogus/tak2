#include "port/types.h"
extern "C" int fn_8013E854(int k) { switch (k) { case 0xf000: return 0xa00; case 0xf100: return 0xb00; case 0x1400: return 0xc00; case 0: return 0xd00; case 0x100: case 0x102: case 0x200: case 0x300: case 0x1900: case 0x1c00: case 0x2100: return -1; } return -1; }
