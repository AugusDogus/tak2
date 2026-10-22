#ifndef GAME_VTAB_HOST_H
#define GAME_VTAB_HOST_H
// Host twin of game/vtab.h: the VSn slot padding is accounted for by tools/port/gmtest/vtab_twin.py (each `virtual` method becomes an inline gvcall through
// the guest vtable), so the macros expand to nothing.
#define VS1(x)
#define VS2(x)
#define VS3(x)
#define VS4(x)
#define VS5(x)
#define VS6(x)
#define VS7(x)
#define VS8(x)
#endif
