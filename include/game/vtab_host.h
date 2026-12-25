#ifndef GAME_VTAB_HOST_H
#define GAME_VTAB_HOST_H
// For the tests of the port on the host: tools/port/gmtest/vtab_twin.py includes this in the copies that it makes of the sources. There each
// `virtual` method becomes an inline gvcall through the guest vtable. The VSn macros stood for unknown slots in front of a method and
// expand to nothing.
#define VS1(x)
#define VS2(x)
#define VS3(x)
#define VS4(x)
#define VS5(x)
#define VS6(x)
#define VS7(x)
#define VS8(x)
#endif
