// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    char pad;
    U8 flags;
    U16 flags2;
} InstanceFlags;
}
// Sets or clears the flag bits (byte +1: 0x12, halfword +2: 0x1400).
extern "C" void Instance__SetHolographic(InstanceFlags *instance, int enabled) {
    if (enabled) {
        instance->flags |= 0x12;
        instance->flags2 |= 0x1400;
    } else {
        instance->flags &= (unsigned char)~0x12;
        instance->flags2 &= (unsigned short)~0x1400;
    }
}
