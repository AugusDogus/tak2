#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo gLevels[];

extern char lbl_80346DD4[], lbl_80346DE4[], lbl_80346BBC[], lbl_80346DF8[], lbl_80346E04[];
}
#define DINKY(off) F(Widget*, F(char*, gGame, 0xdc), off)

// Script (mode, which): fill and show the dinky menu (+0xb4 title, +0xb8 option, +0xa8, +0xac).
extern "C" void DinkyTemple__ShowBackAndAdvance(char* a, void* b) {
    int mode = ts_PopInt(a, b);
    int which = ts_PopInt(a, b);
    char* st = F(char*, gGame, 0xdc);
    Widget* t = F(Widget*, st, 0xb4);
    if (t && F(Widget*, st, 0xb8)) {
        switch (mode) {
        case 0:
        default: t->SetText(lbl_80346DD4); break;
        case 1: t->SetText(lbl_80346DE4); break;
        case 2: t->SetText(lbl_80346BBC); break;
        }
        if (which == 0) DINKY(0xb8)->SetText(lbl_80346DF8);
        else DINKY(0xb8)->SetText(lbl_80346E04);
        DINKY(0xb4)->Show();
        DINKY(0xb4)->Refresh();
        DINKY(0xb8)->Show();
        DINKY(0xb8)->Refresh();
        DINKY(0xa8)->Show();
        DINKY(0xa8)->Refresh();
        DINKY(0xac)->Show();
        DINKY(0xac)->Refresh();
    }
}
