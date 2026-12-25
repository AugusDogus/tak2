#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { S32 pad0; S32 level; char pad8[8]; U32 players; char pad14[4]; S32 split; S32 timer; };
struct Globals {
    char pad0[0x3c]; S32 ctrl; char pad40[0x3a0 - 0x40];
    GP(LevelInfo) info; char pad3a4[0x3d0 - 0x3a4];
    S32 view[2]; S32 split; GP(char) players[2];
};
struct World { char pad[0x20]; U32 flags; char pad2[0x34 - 0x24]; };
extern "C" {
extern World gLevels[];
char* fn_8029ABE0(int);
void View__SetViewportRect(void*, float, float, float, float);
void fn_8029C088(int, int);
}
// Set up one or two viewports: split side by side in worlds flagged 0x2000, otherwise stacked;
// one full-screen viewport when not split (owns its literals).
extern "C" void fn_80065968(Globals* g, int split)
{
    if (split) {
        if (gLevels[g->info->level].flags & 0x2000) {
            View__SetViewportRect(fn_8029ABE0(g->view[0]) + 0xc, 0.0f, 0.0f, 0.5f, 1.0f);
            View__SetViewportRect(fn_8029ABE0(g->view[1]) + 0xc, 0.5f, 0.0f, 0.5f, 1.0f);
        } else {
            View__SetViewportRect(fn_8029ABE0(g->view[0]) + 0xc, 0.0f, 0.0f, 1.0f, 0.5f);
            View__SetViewportRect(fn_8029ABE0(g->view[1]) + 0xc, 0.0f, 0.5f, 1.0f, 0.5f);
        }
        g->split = 2;
        g->info->split = 2;
        fn_8029C088(g->view[1], 1);
    } else {
        View__SetViewportRect(fn_8029ABE0(g->view[0]) + 0xc, 0.0f, 0.0f, 1.0f, 1.0f);
        g->split = 1;
        g->info->split = 1;
        fn_8029C088(g->view[1], 0);
    }
}
