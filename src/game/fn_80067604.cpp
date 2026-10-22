#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405788;
void fn_8025BB40(char*, float);
void fn_8025BBB4(char*, float);
void fn_8025BC0C(char*, float);
}
struct LevelInfo { char pad[0x28]; F32 a; F32 b; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x38b0 - 0x3a4]; S32 ready; };
// Push the level's two camera values to lbl_80405788; 3 = not ready, 4 = done.
extern "C" int fn_80067604(Game* g)
{
    int r;
    if (g->ready == 0) r = 3;
    else {
        fn_8025BB40(lbl_80405788, g->info->a);
        fn_8025BBB4(lbl_80405788, g->info->b);
        fn_8025BC0C(lbl_80405788, g->info->a);
        r = 4;
    }
    return r;
}
