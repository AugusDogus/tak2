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

extern char lbl_80346DD4[], lbl_80346DE4[], lbl_80346BBC[], lbl_80346DF8[], lbl_80346E04[];
}
#define DINKY(off) F(Widget*, F(char*, lbl_80404EDC, 0xdc), off)

// Script (mode, which): fill and show the dinky menu (+0xb4 title, +0xb8 option, +0xa8, +0xac).
extern "C" void fn_80020E64(char* a, void* b) {
    int mode = fn_802AB650(a, b);
    int which = fn_802AB650(a, b);
    char* st = F(char*, lbl_80404EDC, 0xdc);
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
