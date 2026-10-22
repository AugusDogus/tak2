#ifndef GAME_VTAB_H
#define GAME_VTAB_H
#ifdef TAK2_HOST
#error "game/vtab.h: virtual slot padding (matching build only); see docs/port/portable_source.md, Virtual classes"
#endif
// Dummy virtual slots, to place a real virtual at a given vtable entry (region-B units).
// g++ 2.95 vtable: 8-byte header, then 8-byte entries (delta short + pfn at +4), so a call whose
// delta is at vtable+D and pfn at +D+4 is virtual number (D - 8) / 8 (0-based) in declaration order.
// VS1..VS8(x) declare that many unused slots named x0.., so distinct x per use within a class.
#define VS1(x) virtual void x##0();
#define VS2(x) VS1(x) virtual void x##1();
#define VS3(x) VS2(x) virtual void x##2();
#define VS4(x) VS3(x) virtual void x##3();
#define VS5(x) VS4(x) virtual void x##4();
#define VS6(x) VS5(x) virtual void x##5();
#define VS7(x) VS6(x) virtual void x##6();
#define VS8(x) VS7(x) virtual void x##7();
#endif
