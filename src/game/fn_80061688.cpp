#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern GP(char) lbl_80404F64;
void fn_80060A38(int);
}
// Mark every collectible 0..31 the player's inventory shows (slot 0x12) as found (owns its
// literal).
extern "C" void fn_80061688(void)
{
    char* pl = ((Globals*)lbl_80404F64)->Get(0);
    for (int i = 0; i <= 31; i++) {
        int bit = 1 << i;
        char* inv = F(char*, pl, 0x5bf8);
        int shown = 0;
        if (!(F(float, inv, 0xf0) <= 0.0f)) {
            if (!bit || (F(unsigned, inv, 0xf4) & bit)) shown = 1;
        }
        if (shown) fn_80060A38(i);
    }
}
