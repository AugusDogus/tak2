#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern Levels lbl_803C64B4;
extern GP(char) lbl_80404EDC;
extern S32 lbl_80404EE4;
void fn_800680E4(void*, int, int);
}
struct LevelInfo { char pad[0x20]; S32 state; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Go to the hub level 0x34 (state 5), remembering the current one (owns its literal).
extern "C" void fn_80070C48(Game* g)
{
    Levels* l = &lbl_803C64B4;
    l->prev = l->cur;
    g->info->state = 5;
    l->cur = 0x34;
    char* m = lbl_80404EDC;
    F(float, m, 0xe4) = 0.0f;
    F(int, m, 0xe8) = 0;
    lbl_80404EE4 = 0;
    fn_800680E4(g, l->cur, 0);
}
