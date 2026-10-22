#include "port/types.h"
extern "C" {
void fn_802B89D8(int, int, int, int, int, int, int, int);
void fn_802B8B18(void);
}
struct LevelInfo { char pad[0x10]; S32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Set up the three render layers (layer 0 split per player) and apply them.
extern "C" void fn_80070DB8(Game* g)
{
    fn_802B89D8(0, g->info->players, 0, 0x80, 0x80, 0, 0, 0);
    fn_802B89D8(1, 0, 0, 0, 0, 0, 0, 0);
    fn_802B89D8(2, 0, 0, 0, 0, 0, 0, 0);
    fn_802B8B18();
}
