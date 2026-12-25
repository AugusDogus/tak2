#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Item { char pad[0x14]; S32 found; char pad2[0x28 - 0x18]; };
struct Slot { F32 amount; U32 bits; S32 pad; };   // 12 bytes
struct Inv {
    char pad[0x18];
    Slot slots[32];
    int Has(int slot, int bit) { return slots[slot].amount > 0.0f && (!bit || (slots[slot].bits & bit)); }
};
extern "C" {
extern GP(char) lbl_80404F64;
extern Item lbl_8039A5CC[];
int fn_8011B9B8(char*, int, int, float);   // (inventory, slot, bit, amount): the original passes slot in r4 and bit in r5
}

// Mark item i found; unless the player's inventory already shows it (slot 0x12 for items 0..31,
// 0x13 for 32..63, one bit each), refresh the inventory.
extern "C" void fn_80060A38(int i)
{
    int bit = 1;
    lbl_8039A5CC[i].found = bit;
    int slot;
    if (i <= 31) {
        bit <<= i;
        slot = 0x12;
    } else {
        slot = 0x13;
        bit <<= i - 32;
    }
    char* pl = ((Globals*)lbl_80404F64)->Get(0);
    if (!F(Inv*, pl, 0x5bf8)->Has(slot, bit)) fn_8011B9B8(F(char*, pl, 0x5bf8), slot, bit, 1.0f);
}
