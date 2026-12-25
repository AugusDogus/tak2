#include "port/types.h"
struct Slot { F32 amount; U32 bits; S32 pad; };   // 12 bytes
struct Inv {
    char pad[0x18];
    Slot slots[32];
    int Has(int i, U32 m) { int ok = 0; if (slots[i].amount > 0.0f && (!m || (slots[i].bits & m))) ok = 1; return ok; }
};
struct Player { char pad[0x5bf8]; GP(Inv) inv; Inv* GetInv() { return inv; } };
struct Globals { char pad[0x3dc]; GP(Player) players[2]; U32 count; Player* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern GP(Globals) lbl_80404F64;
void fn_80060A38(int);
}
enum { kNumItems = 30 };   // entries of lbl_8039A5CC (0x4B0 bytes, 0x28 each)

// Mark every collectible the player's inventory shows as found (one bit each in slot 0x12 for
// items 0..31, slot 0x13 for the ones above, of which there are none).
extern "C" void fn_80061688(void)
{
    Player* pl = lbl_80404F64->Get(0);
    int i;
    for (i = 0; i <= 31; i++) {
        if (pl->GetInv()->Has(0x12, 1 << i)) fn_80060A38(i);
    }
    for (i = 32; i < kNumItems; i++) {
        if (pl->GetInv()->Has(0x13, 1 << (i - 32))) fn_80060A38(i);
    }
}
