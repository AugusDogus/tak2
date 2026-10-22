#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo lbl_80399440[];

}

struct DinkyState { char pad[0x28]; S32 levels[18]; S32 count; S32 cursor; };

// Script (step): move the dinky level cursor (+0x74) by step, wrapping, skipping levels that
// do not fit the player count; the chosen level id goes to +0xb0. Pushes the new cursor.
extern "C" void fn_80020940(char* a, void* b) {
    int step = fn_802AB650(a, b);
    int i = F(DinkyState*, lbl_80404EDC, 0xdc)->cursor;
    char* g;
    do {
        i += step;
        if (i < 0) i = F(DinkyState*, lbl_80404EDC, 0xdc)->count - 1;
        g = lbl_80404EDC;
        DinkyState* st = F(DinkyState*, g, 0xdc);
        if (i > st->count - 1) i = 0;
        F(int, g, 0xb0) = st->levels[i];
    } while (!F(int, g, 0xf0) ? (lbl_80399440[F(int, g, 0xb0)].flags & 0x10)
                              : !(lbl_80399440[F(int, g, 0xb0)].flags & 0x10) && !(lbl_80399440[F(int, g, 0xb0)].flags & 0x40));
    F(DinkyState*, lbl_80404EDC, 0xdc)->cursor = i;
    fn_802AB564(a, b, i);
}
