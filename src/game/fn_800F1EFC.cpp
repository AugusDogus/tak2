#include "port/types.h"
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
extern "C" GP(World) gWorld;
extern "C" int fn_800F1EFC(void) {
    switch (gWorld->level->cur) {
    case 0x2: return 0;
    case 0x8: return 0;
    case 0x9: return 0;
    case 0x15: return 0;
    case 0x17: return 0;
    case 0x18: return 0;
    case 0x19: case 0x1a: case 0x1b: return 0;
    case 0x1c: return 0;
    case 0x1d: return 0;
    case 0x1e: return 0;
    case 0x1f: return 0;
    case 0x20: return 0;
    case 0x21: return 0;
    case 0x22: return 0;
    case 0x23: case 0x24: return 0;
    case 0x25: return 0;
    case 0x26: case 0x27: return 0;
    case 0x28: case 0x29: return 0;
    default: return 0;
    }
}
